#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <assert.h>
#include <Combiner.h>
#include <Graphics/OpenGLContext/opengl_CachedFunctions.h>
#include <Graphics/OpenGLContext/opengl_Utils.h>
#include "glsl_Utils.h"
#include "glsl_CombinerProgramImpl.h"

using namespace glsl;

FixedProgramSource * FixedProgramSource::s_source = nullptr;

CombinerProgramImpl::CombinerProgramImpl(const CombinerKey & _key,
	GLuint _program,
	opengl::CachedUseProgram * _useProgram,
	const CombinerInputs & _inputs,
	UniformGroups && _uniforms,
	std::unique_ptr<UniformTable> _table)
: m_bNeedUpdate(true)
, m_key(_key)
, m_program(_program)
, m_useProgram(_useProgram)
, m_inputs(_inputs)
, m_uniforms(std::move(_uniforms))
, m_table(std::move(_table))
, m_pVersion(&m_general)
, m_canFix(false)
{
	m_general.program = m_program;
	if (!m_table)
		return;
	m_table->locate(_program, m_general.sent);
	static const char * strOff = getenv("G64N_FIXED");
	m_canFix = (strOff == nullptr || *strOff != '0') && FixedProgramSource::s_source != nullptr;
}

CombinerProgramImpl::~CombinerProgramImpl()
{
	m_useProgram->useProgram(graphics::ObjectHandle::null);
	glDeleteProgram(GLuint(m_program));
	for (auto & version : m_versions) {
		if (version->program.isNotNull())
			glDeleteProgram(GLuint(version->program));
		if (version->job != nullptr)
			glbg_free(version->job);
	}
}

CombinerProgramImpl::Version * CombinerProgramImpl::_version()
{
	if (!m_canFix)
		return &m_general;
	if (m_source.empty()) {
		if (!FixedProgramSource::s_source->getFragmentShader(m_key, m_inputs, m_source)) {
			m_canFix = false;
			return &m_general;
		}
		m_table->findModes(m_source);
	}
	m_table->getModes(m_modes);
	Version * pVersion = nullptr;
	if (m_pVersion != &m_general && m_pVersion->modes == m_modes)
		pVersion = m_pVersion;
	for (size_t i = 0; i < m_versions.size() && pVersion == nullptr; ++i) {
		if (m_versions[i]->modes == m_modes)
			pVersion = m_versions[i].get();
	}
	if (pVersion == nullptr) {
		m_versions.emplace_back(new Version);
		pVersion = m_versions.back().get();
		pVersion->modes = m_modes;
	}
	if (pVersion->program.isNotNull())
		return pVersion;
	if (!pVersion->failed && ++pVersion->draws > 8)
		_makeVersion(*pVersion);
	return pVersion->program.isNotNull() ? pVersion : &m_general;
}

void CombinerProgramImpl::_makeVersion(Version & _version)
{
	// Until it is there, the general one draws the same.
	if (_version.job != nullptr) {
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
		return;
	}
	if (glbg_available()) {
		_version.job = FixedProgramSource::s_source->startFixedProgram(m_key, m_inputs,
			m_table->fixModes(m_source, _version.modes), m_table->names());
		return;
	}
	const GLuint program = FixedProgramSource::s_source->createFixedProgram(m_key, m_inputs,
		m_table->fixModes(m_source, _version.modes));
	if (program == 0) {
		_version.failed = true;
		return;
	}
	_version.program = graphics::ObjectHandle(program);
	m_table->locate(program, _version.sent);
}

void CombinerProgramImpl::activate()
{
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
	if (m_table->changed || m_pVersion == &m_general) {
		m_pVersion = _version();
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
