#include <cctype>
#include <cstring>
#include <iomanip>
#include <sstream>
#include "glsl_UniformTable.h"

using namespace glsl;

thread_local UniformTable * UniformTable::s_current = nullptr;

namespace {

const u32 notFixed = 0x7FC0F1EDu;	// a NaN no uniform is set to

u32 wordsOf(UniformTable::Type _type)
{
	switch (_type) {
	case UniformTable::Type::i1:
	case UniformTable::Type::f1:
		return 1;
	case UniformTable::Type::i2:
	case UniformTable::Type::f2:
		return 2;
	case UniformTable::Type::f3:
		return 3;
	default:
		return 4;
	}
}

// Integers that aren't modes.
bool isValue(const std::string & _name)
{
	return _name == "uConvertParams" || _name == "uMSAASamples" || _name == "uZlutImage" || _name == "uDepthTex" ||
		_name.compare(0, 4, "uTex") == 0 && _name.size() == 5 || _name.compare(0, 6, "uMSTex") == 0 && _name.size() == 7;
}

struct Declaration {
	size_t begin = std::string::npos;	// from 'uniform'
	size_t end = 0;						// past its ';'
	std::string precisionAndType;
	std::string type;
};

// "uniform lowp ivec2 uFbMonochrome;", "uniform highp vec2 uTexWrap[2];"
Declaration findUniform(const std::string & _source, const std::string & _name)
{
	static const std::string uniform("uniform ");
	Declaration res;
	for (size_t pos = _source.find(uniform); pos != std::string::npos; pos = _source.find(uniform, pos + 1)) {
		const size_t end = _source.find(';', pos);
		if (end == std::string::npos)
			break;
		std::istringstream words(_source.substr(pos + uniform.size(), end - pos - uniform.size()));
		std::vector<std::string> parts;
		std::string word;
		while (words >> word)
			parts.push_back(word);
		if (parts.size() < 2)
			continue;
		const std::string & last = parts.back();
		if (last.substr(0, last.find('[')) != _name)
			continue;
		res.begin = pos;
		res.end = end + 1;
		res.type = parts[parts.size() - 2];
		for (size_t i = 0; i + 1 < parts.size(); ++i)
			res.precisionAndType += parts[i] + " ";
		break;
	}
	return res;
}

// Is it there again, past its declaration?
bool isUsed(const std::string & _source, const std::string & _name)
{
	u32 times = 0;
	for (size_t pos = _source.find(_name); pos != std::string::npos; pos = _source.find(_name, pos + 1)) {
		const char next = pos + _name.size() < _source.size() ? _source[pos + _name.size()] : ' ';
		if (!isalnum(static_cast<unsigned char>(next)) && next != '_' && ++times > 1)
			return true;
	}
	return false;
}

std::string baseName(const std::string & _name)
{
	return _name.substr(0, _name.find('['));
}

void replaceAll(std::string & _source, const std::string & _from, const std::string & _to)
{
	for (size_t pos = _source.find(_from); pos != std::string::npos; pos = _source.find(_from, pos + _to.size()))
		_source.replace(pos, _from.size(), _to);
}

} // nameless namespace

s32 UniformTable::add(const char * _name, GLint _loc, Type _type)
{
	Slot slot;
	slot.name = _name;
	slot.loc = _loc;
	slot.type = _type;
	slot.at = static_cast<u32>(m_values.size());
	slot.words = wordsOf(_type);
	m_values.resize(m_values.size() + slot.words, 0u);
	m_slots.push_back(slot);
	return static_cast<s32>(m_slots.size()) - 1;
}

void UniformTable::set(s32 _slot, const void * _values)
{
	const Slot & slot = m_slots[_slot];
	memcpy(m_values.data() + slot.at, _values, slot.words * sizeof(u32));
	changed = true;
}

s32 UniformTable::_find(const char * _name) const
{
	for (size_t i = 0; i < m_slots.size(); ++i) {
		if (m_slots[i].name == _name)
			return static_cast<s32>(i);
	}
	return -1;
}

f32 UniformTable::_float(s32 _slot, u32 _component) const
{
	f32 res;
	memcpy(&res, m_values.data() + m_slots[_slot].at + _component, sizeof(res));
	return res;
}

void UniformTable::findModes(const std::string & _fragmentShader)
{
	m_modes.clear();
	for (size_t i = 0; i < m_slots.size(); ++i) {
		const Slot & slot = m_slots[i];
		const std::string name = baseName(slot.name);
		Mode mode;
		mode.slot = static_cast<s32>(i);
		mode.folded = false;
		mode.usual = 0.0f;
		switch (slot.type) {
		case Type::i1:
		case Type::i2:
		case Type::i4:
			if (isValue(name))
				continue;
			break;
		case Type::f2:
			if (name == "uTexWrapEn" || name == "uTexClampEn" || name == "uTexMirrorEn" || name == "uBilinearOffset")
				break;
			mode.folded = true;
			if (name == "uHDRatio" || name == "uShiftScale")
				mode.usual = 1.0f;
			else if (name != "uCacheOffset" && name != "uTexCoordOffset")
				continue;
			break;
		default:
			continue;
		}
		if (findUniform(_fragmentShader, name).begin != std::string::npos && isUsed(_fragmentShader, name))
			m_modes.push_back(mode);
	}

	for (u32 t = 0; t < 2; ++t) {
		auto find = [&](const char * _name) {
			return _find((std::string(_name) + (t == 0 ? "[0]" : "[1]")).c_str());
		};
		Tile & tile = m_tiles[t];
		tile.wrap = find("uTexWrap");
		tile.clamp = find("uTexClamp");
		tile.wrapEn = find("uTexWrapEn");
		tile.clampEn = find("uTexClampEn");
		tile.mirrorEn = find("uTexMirrorEn");
		tile.size = find("uTexSize");
		if (tile.wrap < 0 || tile.clamp < 0 || tile.wrapEn < 0 || tile.clampEn < 0 || tile.mirrorEn < 0 || tile.size < 0)
			tile = Tile();
	}
}

void UniformTable::getModes(std::vector<u32> & _modes) const
{
	_modes.clear();

	// What clampWrapMirror() can leave out for this tile, and whether wrap2D() has anything to do after it.
	u32 inside[2] = { 0u, 0u };
	f32 enable[2][3][2];	// wrap, clamp, mirror
	for (u32 t = 0; t < 2; ++t) {
		const Tile & tile = m_tiles[t];
		if (tile.wrap < 0)
			continue;
		inside[t] = 1u;
		for (u32 i = 0; i < 2; ++i) {
			const f32 wrap = _float(tile.wrap, i);
			const f32 clamp = _float(tile.clamp, i);
			const f32 size = _float(tile.size, i);
			bool wrapEn = _float(tile.wrapEn, i) != 0.0f;
			bool mirrorEn = _float(tile.mirrorEn, i) != 0.0f;
			const bool clampEn = _float(tile.clampEn, i) != 0.0f;
			if (clampEn && clamp >= 0.0f && clamp < wrap)
				wrapEn = mirrorEn = false;	// nothing past the clamp is left to repeat
			const bool in = wrapEn ? (wrap >= 1.0f && wrap <= size) :
				(!mirrorEn && clampEn && clamp >= 0.0f && clamp < size);
			if (!in)
				inside[t] = 0u;
			enable[t][0][i] = wrapEn ? 1.0f : 0.0f;
			enable[t][1][i] = clampEn ? 1.0f : 0.0f;
			enable[t][2][i] = mirrorEn ? 1.0f : 0.0f;
		}
	}
	_modes.push_back(inside[0] | (inside[1] << 1));

	for (const Mode & mode : m_modes) {
		const Slot & slot = m_slots[mode.slot];
		const u32 * values = m_values.data() + slot.at;
		if (mode.folded) {
			const bool usual = _float(mode.slot, 0) == mode.usual && _float(mode.slot, 1) == mode.usual;
			_modes.push_back(usual ? 1u : notFixed);
			continue;
		}
		const f32 * pEnable = nullptr;
		for (u32 t = 0; t < 2 && pEnable == nullptr; ++t) {
			const Tile & tile = m_tiles[t];
			if (tile.wrap < 0)
				continue;
			if (mode.slot == tile.wrapEn)
				pEnable = enable[t][0];
			else if (mode.slot == tile.clampEn)
				pEnable = enable[t][1];
			else if (mode.slot == tile.mirrorEn)
				pEnable = enable[t][2];
		}
		if (pEnable != nullptr)
			values = reinterpret_cast<const u32*>(pEnable);
		for (u32 i = 0; i < slot.words; ++i) {
			u32 value;
			memcpy(&value, values + i, sizeof(value));
			_modes.push_back(value);
		}
	}
}

std::string UniformTable::fixModes(const std::string & _fragmentShader, const std::vector<u32> & _modes) const
{
	std::string source(_fragmentShader);

	// Arrays of two are fixed only when both their elements are, or the other isn't used by this shader.
	struct Value {
		std::string name;
		std::string element[2];
		bool fixed = true;
	};
	std::vector<Value> values;

	size_t at = 1;
	for (const Mode & mode : m_modes) {
		const Slot & slot = m_slots[mode.slot];
		const std::string name = baseName(slot.name);
		const u32 index = slot.name.size() > name.size() && slot.name[name.size() + 1] == '1' ? 1 : 0;
		Value * pValue = nullptr;
		for (Value & value : values) {
			if (value.name == name)
				pValue = &value;
		}
		if (pValue == nullptr) {
			values.emplace_back();
			pValue = &values.back();
			pValue->name = name;
		}

		std::stringstream ss;
		if (mode.folded) {
			if (_modes[at++] == notFixed)
				pValue->fixed = false;
			ss << std::fixed << std::setprecision(1) << "vec2(" << mode.usual << ")";
		} else {
			const bool isFloat = slot.type == Type::f2;
			if (slot.words > 1)
				ss << (isFloat ? "vec" : "ivec") << slot.words << "(";
			for (u32 i = 0; i < slot.words; ++i) {
				const u32 word = _modes[at++];
				if (i > 0)
					ss << ", ";
				if (isFloat) {
					f32 value;
					memcpy(&value, &word, sizeof(value));
					ss << std::fixed << std::setprecision(2) << value;
				} else
					ss << static_cast<s32>(word);
			}
			if (slot.words > 1)
				ss << ")";
		}
		pValue->element[index] = ss.str();
	}

	for (const Value & value : values) {
		if (!value.fixed)
			continue;
		const Declaration decl = findUniform(source, value.name);
		if (decl.begin == std::string::npos)
			continue;
		const std::string text = source.substr(decl.begin, decl.end - decl.begin);
		std::string constant = "const " + decl.precisionAndType + value.name;
		if (text.find('[') != std::string::npos) {
			const std::string & first = value.element[0].empty() ? value.element[1] : value.element[0];
			const std::string & second = value.element[1].empty() ? value.element[0] : value.element[1];
			constant += "[2] = " + decl.type + "[2](" + first + ", " + second + ");";
		} else
			constant += " = " + value.element[0] + ";";
		source.replace(decl.begin, decl.end - decl.begin, constant);
	}

	for (u32 t = 0; t < 2; ++t) {
		if ((_modes[0] & (1u << t)) == 0u)
			continue;
		const std::string size = t == 0 ? ", uTexSize[0])" : ", uTexSize[1])";
		replaceAll(source, "wrap2D(tc00" + size, "(tc00)");
		replaceAll(source, "wrap2D(tc11" + size, "(tc11)");
	}
	return source;
}

void UniformTable::locate(GLuint _program, Sent & _sent) const
{
	_sent.locs.clear();
	for (const Slot & slot : m_slots)
		_sent.locs.push_back(glGetUniformLocation(_program, slot.name.c_str()));
	_sent.values = m_values;
	_sent.any = false;
}

void UniformTable::locate(Sent & _sent) const
{
	_sent.locs.clear();
	for (const Slot & slot : m_slots)
		_sent.locs.push_back(slot.loc);
	_sent.values = m_values;
	_sent.any = false;
}

void UniformTable::located(const int * _places, Sent & _sent) const
{
	_sent.locs.assign(_places, _places + m_slots.size());
	_sent.values = m_values;
	_sent.any = false;
}

std::vector<const char *> UniformTable::names() const
{
	std::vector<const char *> res;
	for (const Slot & slot : m_slots)
		res.push_back(slot.name.c_str());
	return res;
}

void UniformTable::send(Sent & _sent) const
{
	for (size_t i = 0; i < m_slots.size(); ++i) {
		const Slot & slot = m_slots[i];
		const GLint loc = _sent.locs[i];
		if (loc < 0)
			continue;
		const u32 * values = m_values.data() + slot.at;
		u32 * sent = _sent.values.data() + slot.at;
		bool same = _sent.any;
		for (u32 k = 0; k < slot.words && same; ++k)
			same = values[k] == sent[k];
		if (same)
			continue;
		memcpy(sent, values, slot.words * sizeof(u32));
		s32 iv[4];
		f32 fv[4];
		memcpy(iv, values, slot.words * sizeof(u32));
		memcpy(fv, values, slot.words * sizeof(u32));
		switch (slot.type) {
		case Type::i1:
			glUniform1i(loc, iv[0]);
			break;
		case Type::i2:
			glUniform2i(loc, iv[0], iv[1]);
			break;
		case Type::i4:
			glUniform4i(loc, iv[0], iv[1], iv[2], iv[3]);
			break;
		case Type::f1:
			glUniform1f(loc, fv[0]);
			break;
		case Type::f2:
			glUniform2f(loc, fv[0], fv[1]);
			break;
		case Type::f3:
			glUniform3fv(loc, 1, fv);
			break;
		case Type::f4:
			glUniform4fv(loc, 1, fv);
			break;
		}
	}
	_sent.any = true;
}
