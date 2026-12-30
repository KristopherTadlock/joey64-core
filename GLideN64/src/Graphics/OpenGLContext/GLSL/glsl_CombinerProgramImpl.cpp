#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <assert.h>
#include <Combiner.h>
#include <Graphics/OpenGLContext/opengl_CachedFunctions.h>
#include <Graphics/OpenGLContext/opengl_Utils.h>
#include "glsl_Utils.h"
#include "glsl_CombinerProgramImpl.h"
#include "glsl_Simplify.h"

using namespace glsl;

FixedProgramSource * FixedProgramSource::s_source = nullptr;

CombinerProgramImpl::CombinerProgramImpl(const CombinerKey & _key,
	GLuint _program,
	opengl::CachedUseProgram * _useProgram,
	const CombinerInputs & _inputs,
	UniformGroups && _uniforms,
	std::unique_ptr<UniformTable> _table,
	const std::string & _source)
: m_bNeedUpdate(true)
, m_key(_key)
, m_program(_program)
, m_useProgram(_useProgram)
, m_inputs(_inputs)
, m_uniforms(std::move(_uniforms))
, m_table(std::move(_table))
, m_pVersion(&m_general)
, m_pWanted(nullptr)
, m_canFix(false)
, m_deferred(_program == 0)
{
	m_general.program = m_program;
	if (!m_table)
		return;
	if (!m_deferred)
		m_table->locate(m_general.sent);
	static const char * strOff = getenv("G64N_FIXED");
	m_canFix = (strOff == nullptr || *strOff != '0') && FixedProgramSource::s_source != nullptr;
	if (!_source.empty()) {
		m_source = std::make_shared<const std::string>(_source);
		m_table->findModes(_source);
	}
}

namespace {

// What a program's source is made of, on another thread. Of the table it takes only what stays as it is.
struct Recipe {
	std::shared_ptr<const std::string> source;
	std::shared_ptr<const UniformTable> table;
	std::vector<u32> modes;
	bool fixed;
};

char * writeSource(void * _recipe, bool _wanted)
{
	std::unique_ptr<Recipe> pRecipe(static_cast<Recipe*>(_recipe));
	if (!_wanted)
		return nullptr;
	return strdup((pRecipe->fixed ? simplifyShader(pRecipe->table->fixModes(*pRecipe->source, pRecipe->modes)) :
		*pRecipe->source).c_str());
}

} // nameless namespace

CombinerProgramImpl::Version::~Version()
{
	if (program.isNotNull())
		glDeleteProgram(GLuint(program));
	if (job != nullptr)
		glbg_free(job);
}

CombinerProgramImpl::~CombinerProgramImpl()
{
	m_useProgram->useProgram(graphics::ObjectHandle::null);
}

// The version with the modes of this draw.
CombinerProgramImpl::Version * CombinerProgramImpl::_find()
{
	m_table->getModes(m_modes);
	if (m_pVersion != nullptr && m_pVersion != &m_general && m_pVersion->modes == m_modes)
		return m_pVersion;
	for (auto & version : m_versions) {
		if (version->modes == m_modes)
			return version.get();
	}
	m_versions.emplace_back(new Version);
	Version * pVersion = m_versions.back().get();
	pVersion->modes = m_modes;
	return pVersion;
}

// What there is to draw with. A version with the draw's modes as constants takes a fraction of the time the general
// program takes, to make and to draw with, so it comes first. The general one is for the draws that go on changing
// their modes: it is made when nobody waits, and then draws until the version is worth making.
CombinerProgramImpl::Version * CombinerProgramImpl::_version()
{
	m_pWanted = nullptr;
	if (m_canFix && !m_source) {
		std::string source;
		if (FixedProgramSource::s_source->getFragmentShader(m_key, m_inputs, source)) {
			m_table->findModes(source);
			m_source = std::make_shared<const std::string>(source);
		} else
			m_canFix = false;
	}
	if (m_general.job != nullptr)
		_take(m_general);
	const bool general = m_general.program.isNotNull();
	if (m_canFix) {
		Version * pVersion = _find();
		if (pVersion->program.isNotNull())
			return pVersion;
		if (pVersion->job != nullptr)
			_take(*pVersion);
		else if (!pVersion->failed && (!general || ++pVersion->draws > 8))
			_start(*pVersion, general ? GLBG_SOON : GLBG_NOW);
		if (pVersion->program.isNotNull())
			return pVersion;
		if (!general && !pVersion->failed) {
			if (m_versions.size() > 1 && m_general.job == nullptr && !m_general.failed)
				_start(m_general, GLBG_LATER);
			m_pWanted = pVersion;
			return nullptr;
		}
	}
	if (!general) {
		if (m_general.job == nullptr && !m_general.failed)
			_start(m_general, GLBG_NOW);
		m_pWanted = m_general.failed ? nullptr : &m_general;
		return m_general.program.isNotNull() ? &m_general : nullptr;
	}
	return &m_general;
}

void CombinerProgramImpl::_start(Version & _version, glbg_rank _rank)
{
	if (glbg_available()) {
		Recipe * pRecipe = new Recipe{ m_source, m_table, _version.modes, &_version != &m_general };
		_version.job = FixedProgramSource::s_source->startFixedProgram(m_key, m_inputs, writeSource, pRecipe, m_table->names(), _rank);
		return;
	}
	const GLuint program = FixedProgramSource::s_source->createFixedProgram(m_key, m_inputs,
		simplifyShader(m_table->fixModes(*m_source, _version.modes)));
	if (program == 0) {
		_version.failed = true;
		return;
	}
	_version.program = graphics::ObjectHandle(program);
	m_table->locate(program, _version.sent);
}

void CombinerProgramImpl::_take(Version & _version)
{
	if (!glbg_done(_version.job))
		return;
	const int * places;
	const GLuint made = glbg_result(_version.job, &places);
	if (made != 0) {
		_version.program = graphics::ObjectHandle(made);
		m_table->located(places, _version.sent);
	} else
		_version.failed = true;
	glbg_free(_version.job);
	_version.job = nullptr;
}

bool CombinerProgramImpl::isReady() const
{
	return !m_table || m_pVersion != nullptr;
}

void CombinerProgramImpl::makeReady()
{
	// Twice at most: a version, and the general one when that failed. A third time only without any.
	for (u32 i = 0; i < 3 && !isReady() && m_pWanted != nullptr; ++i) {
		if (m_pWanted->job != nullptr)
			glbg_wait(m_pWanted->job);
		update(false);
	}
}

void CombinerProgramImpl::activate()
{
	if (m_pVersion != nullptr)
		m_useProgram->useProgram(m_pVersion->program);
}

void CombinerProgramImpl::update(bool _force)
{
	_force |= m_bNeedUpdate;
	m_bNeedUpdate = false;
	if (!m_table) {
		m_useProgram->useProgram(m_program);
		for (auto it = m_uniforms.begin(); it != m_uniforms.end(); ++it)
			(*it)->update(_force);
		return;
	}

	for (auto it = m_uniforms.begin(); it != m_uniforms.end(); ++it)
		(*it)->update(_force);
	if (m_table->changed || m_pVersion == nullptr || m_pVersion == &m_general) {
		m_pVersion = _version();
		if (m_pVersion == nullptr)
			return;
		m_useProgram->useProgram(m_pVersion->program);
		m_table->send(m_pVersion->sent);
		m_table->changed = false;
	} else
		m_useProgram->useProgram(m_pVersion->program);
}

const CombinerKey & CombinerProgramImpl::getKey() const
{
	return m_key;
}

bool CombinerProgramImpl::usesTexture() const
{
	return m_inputs.usesTexture();
}

bool CombinerProgramImpl::usesTile(u32 _t) const
{
	return m_inputs.usesTile(_t);
}

bool CombinerProgramImpl::usesShade() const
{
	return m_inputs.usesShade();
}

bool CombinerProgramImpl::usesLOD() const
{
	return m_inputs.usesLOD();
}

bool CombinerProgramImpl::usesHwLighting() const
{
	return m_inputs.usesHwLighting();
}

bool CombinerProgramImpl::getBinaryForm(std::vector<char> & _buffer)
{
	GLint  binaryLength;
	glGetProgramiv(GLuint(m_program), GL_PROGRAM_BINARY_LENGTH, &binaryLength);

	if (binaryLength < 1)
		return false;

	std::vector<char> binary(binaryLength);

	GLenum binaryFormat;
	glGetProgramBinary(GLuint(m_program), binaryLength, &binaryLength, &binaryFormat, binary.data());
	if (opengl::Utils::isGLError())
		return false;

	u64 key = m_key.getMux();
	int inputs(m_inputs);

	int totalSize = sizeof(key)+sizeof(inputs)+sizeof(binaryFormat)+
		sizeof(binaryLength)+binaryLength;
	_buffer.resize(totalSize);

	char* keyData = reinterpret_cast<char*>(&key);
	std::copy_n(keyData, sizeof(key), _buffer.data());
	int offset = sizeof(key);

	char* inputData = reinterpret_cast<char*>(&inputs);
	std::copy_n(inputData, sizeof(inputs), _buffer.data() + offset);
	offset += sizeof(inputs);

	char* binaryFormatData = reinterpret_cast<char*>(&binaryFormat);
	std::copy_n(binaryFormatData, sizeof(binaryFormat), _buffer.data() + offset);
	offset += sizeof(binaryFormat);

	char* binaryLengthData = reinterpret_cast<char*>(&binaryLength);
	std::copy_n(binaryLengthData, sizeof(binaryLength), _buffer.data() + offset);
	offset += sizeof(binaryLength);

	std::copy_n(binary.data(), binaryLength, _buffer.data() + offset);

	return true;
}
