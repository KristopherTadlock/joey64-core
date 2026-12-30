#include <cctype>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <unordered_map>
#include <vector>
#include <Types.h>
#include "glsl_Simplify.h"

namespace {

// A piece of a text that stays where it is: of the source, of the program's own strings or of Simplifier::m_texts.
class Token
{
public:
	Token() : m_text(""), m_size(0) {}
	template <size_t N> Token(const char (&_text)[N]) : m_text(_text), m_size(N - 1) {}
	Token(const char * _text, size_t _size) : m_text(_text), m_size(static_cast<u32>(_size)) {}

	bool operator==(const Token & _other) const
	{
		return m_size == _other.m_size && memcmp(m_text, _other.m_text, m_size) == 0;
	}
	bool operator!=(const Token & _other) const { return !(*this == _other); }
	char operator[](size_t _at) const { return m_text[_at]; }
	char back() const { return m_text[m_size - 1]; }
	const char * begin() const { return m_text; }
	const char * end() const { return m_text + m_size; }
	size_t size() const { return m_size; }
	bool empty() const { return m_size == 0; }
	bool starts(const Token & _with) const { return m_size >= _with.m_size && memcmp(m_text, _with.m_text, _with.m_size) == 0; }
	// Of an integer: what comes after one in a text is no digit.
	long number() const { return atol(m_text); }

private:
	const char * m_text;
	u32 m_size;
};

struct TokenHash
{
	size_t operator()(const Token & _token) const
	{
		u32 hash = 2166136261U;
		for (char c : _token)
			hash = (hash ^ static_cast<unsigned char>(c)) * 16777619U;
		return hash;
	}
};

typedef std::vector<Token> Tokens;

struct Unknown {};	// thrown at what isn't understood

struct Macro {
	bool function = false;
	std::vector<Token> params;
	Tokens body;
};

// One value of a constant: "3", or the tokens of a vector.
struct Constant {
	bool isInt = false;
	bool isArray = false;		// or a vector of integers: elements
	std::vector<Tokens> elements;
};

bool isLetter(char _c)
{
	return (_c >= 'a' && _c <= 'z') || (_c >= 'A' && _c <= 'Z') || _c == '_';
}

bool isDigit(char _c)
{
	return _c >= '0' && _c <= '9';
}

bool isName(const Token & _token)
{
	return !_token.empty() && isLetter(_token[0]);
}

bool isInteger(const Token & _token)
{
	if (_token.empty() || _token.size() > 9)
		return false;
	for (char c : _token) {
		if (!isDigit(c))
			return false;
	}
	return true;
}

Tokens tokenize(const std::string & _text)
{
	Tokens res;
	res.reserve(_text.size() / 3);
	const size_t size = _text.size();
	for (size_t i = 0; i < size;) {
		const char c = _text[i];
		if (isspace((unsigned char)c)) {
			++i;
			continue;
		}
		size_t end = i + 1;
		if (isLetter(c)) {
			while (end < size && (isLetter(_text[end]) || isDigit(_text[end])))
				++end;
		} else if (isDigit(c) || (c == '.' && end < size && isDigit(_text[end]))) {
			while (end < size && ((isLetter(_text[end]) || isDigit(_text[end])) || _text[end] == '.' ||
				((_text[end] == '-' || _text[end] == '+') && (_text[end - 1] == 'e' || _text[end - 1] == 'E') &&
				!(_text[i] == '0' && i + 1 < size && (_text[i + 1] == 'x' || _text[i + 1] == 'X')))))
				++end;
		} else if (end < size) {
			// == != <= >= += -= *= /= &= |= ^= %= && || ++ -- ^^ << >>
			const char d = _text[end];
			if ((d == '=' && strchr("=!<>+-*/&|^%", c) != nullptr) || (d == c && strchr("&|+-^<>", c) != nullptr))
				++end;
		}
		res.emplace_back(_text.data() + i, end - i);
		i = end;
	}
	return res;
}

std::string withoutComments(const std::string & _source)
{
	std::string res;
	res.reserve(_source.size());
	for (size_t i = 0; i < _source.size();) {
		const size_t slash = _source.find('/', i);
		if (slash != i) {
			const size_t end = slash == std::string::npos ? _source.size() : slash;
			res.append(_source, i, end - i);
			i = end;
		} else if (_source.compare(i, 2, "//") == 0) {
			while (i < _source.size() && _source[i] != '\n')
				++i;
		} else if (_source.compare(i, 2, "/*") == 0) {
			const size_t end = _source.find("*/", i + 2);
			if (end == std::string::npos)
				throw Unknown();
			i = end + 2;
			res += ' ';
		} else
			res += _source[i++];
	}
	return res;
}

// The index after the bracket that closes the one at _at.
size_t closing(const Tokens & _tokens, size_t _at)
{
	int depth = 0;
	for (size_t i = _at; i < _tokens.size(); ++i) {
		const Token & token = _tokens[i];
		if (token == "(" || token == "[" || token == "{")
			++depth;
		else if (token == ")" || token == "]" || token == "}") {
			if (--depth == 0)
				return i + 1;
		}
	}
	throw Unknown();
}

class Simplifier
{
public:
	std::string run(const std::string & _source);

private:
	struct Global {
		Tokens tokens;
		Token name;				// empty: always there
		bool function = false;	// or its prototype
		bool body = false;
		bool used = false;
	};

	void _directives(const std::string & _source, std::string & _text);
	Tokens _expand(const Tokens & _tokens, int _depth) const;
	Tokens _constants(const Tokens & _tokens) const;
	void _findConstants(const Tokens & _tokens);
	void _split(const Tokens & _tokens);
	void _use();

	size_t _statement(const Tokens & _tokens, size_t _at, Tokens & _out) const;

	// An expression's value, when it has one; its tokens else.
	struct Value {
		bool known = false;
		long value = 0;
		Tokens tokens;
	};
	Value _condition(const Tokens & _tokens) const;
	Value _parse(const Tokens & _tokens, size_t & _at, int _level) const;

	std::string m_header;
	std::unordered_map<Token, Macro, TokenHash> m_macros;
	std::unordered_map<Token, Constant, TokenHash> m_constants;
	std::vector<Global> m_globals;
	mutable std::deque<std::string> m_texts;	// that tokens are of
};

// Takes out the lines that begin with '#'.
void Simplifier::_directives(const std::string & _source, std::string & _text)
{
	std::vector<bool> on;	// of the #ifs around
	size_t i = 0;
	while (i < _source.size()) {
		std::string line;
		for (;;) {
			const size_t end = _source.find('\n', i);
			std::string part = _source.substr(i, end == std::string::npos ? std::string::npos : end - i);
			i = end == std::string::npos ? _source.size() : end + 1;
			size_t last = part.find_last_not_of(" \t\r");
			if (last != std::string::npos && part[last] == '\\' && i < _source.size()) {
				line += part.substr(0, last) + ' ';
				continue;
			}
			line += part;
			break;
		}
		bool active = true;
		for (bool value : on)
			active = active && value;
		size_t first = line.find_first_not_of(" \t\r");
		if (first == std::string::npos)
			continue;
		if (line[first] != '#') {
			if (active)
				_text += line + '\n';
			continue;
		}
		m_texts.push_back(line.substr(line.find_first_not_of(" \t", first + 1)));
		const std::string & rest = m_texts.back();
		const Tokens tokens = tokenize(rest);
		if (tokens.empty())
			throw Unknown();
		if (tokens[0] == "ifndef" || tokens[0] == "ifdef") {
			if (tokens.size() != 2 || tokens[1].starts("GL_"))
				throw Unknown();
			on.push_back((m_macros.count(tokens[1]) != 0) == (tokens[0] == "ifdef"));
		} else if (tokens[0] == "else") {
			if (on.empty())
				throw Unknown();
			on.back() = !on.back();
		} else if (tokens[0] == "endif") {
			if (on.empty())
				throw Unknown();
			on.pop_back();
		} else if (!active) {
			if (tokens[0] == "if" || tokens[0] == "elif")
				throw Unknown();
		} else if (tokens[0] == "version" || tokens[0] == "extension")
			m_header += "#" + rest + "\n";
		else if (tokens[0] == "define") {
			if (tokens.size() < 2)
				throw Unknown();
			Macro macro;
			size_t at = 2;
			// "NAME(" with nothing between them has parameters
			const size_t name = static_cast<size_t>(tokens[1].begin() - rest.data());
			const size_t after = name + tokens[1].size();
			if (after < rest.size() && rest[after] == '(') {
				macro.function = true;
				for (++at; at < tokens.size() && tokens[at] != ")"; ++at) {
					if (tokens[at] != ",")
						macro.params.push_back(tokens[at]);
				}
				++at;
			}
			macro.body.assign(tokens.begin() + at, tokens.end());
			m_macros[tokens[1]] = macro;
		} else
			throw Unknown();
	}
	if (!on.empty())
		throw Unknown();
}

// "const lowp ivec2 uFbMonochrome = ivec2(0, 0);", "const lowp vec2 uTexWrapEn[2] = vec2[2](vec2(..), vec2(..));"
void Simplifier::_findConstants(const Tokens & _tokens)
{
	int depth = 0;
	for (size_t i = 0; i < _tokens.size(); ++i) {
		const Token & token = _tokens[i];
		if (token == "{" || token == "(")
			++depth;
		else if (token == "}" || token == ")")
			--depth;
		if (depth != 0 || token != "const")
			continue;
		size_t assign = i, end = i;
		while (assign < _tokens.size() && _tokens[assign] != "=" && _tokens[assign] != ";")
			++assign;
		for (end = assign; end < _tokens.size() && _tokens[end] != ";";)
			++end;
		if (end >= _tokens.size() || _tokens[assign] != "=")
			throw Unknown();
		Constant constant;
		const bool array = _tokens[assign - 1] == "]";
		const size_t name = array ? assign - 4 : assign - 1;
		const Token & type = _tokens[name - 1];
		const bool ints = type == "int" || type.starts("ivec");
		size_t at = assign + 1;
		if (!array && type == "int") {
			constant.isInt = true;
			constant.elements.emplace_back(_tokens.begin() + at, _tokens.begin() + end);
			const Tokens & value = constant.elements[0];
			if (value.size() == 2 && value[0] == "-" && isInteger(value[1]))
				constant.elements[0] = { "(", "-", value[1], ")" };
			else if (value.size() != 1 || !isInteger(value[0]))
				continue;
		} else if (array || ints) {
			constant.isArray = true;
			while (at < end && _tokens[at] != "(")
				++at;
			if (at >= end || closing(_tokens, at) != end)
				continue;
			Tokens element;
			int inside = 0;
			for (++at; at < end; ++at) {
				if (inside == 0 && (_tokens[at] == "," || at + 1 == end)) {
					constant.elements.push_back(element);
					element.clear();
					continue;
				}
				if (_tokens[at] == "(")
					++inside;
				else if (_tokens[at] == ")")
					--inside;
				element.push_back(_tokens[at]);
			}
		} else
			continue;
		m_constants[_tokens[name]] = constant;
		i = end;
	}
}

// Constants' names as their values, where a value can stand.
Tokens Simplifier::_constants(const Tokens & _tokens) const
{
	Tokens res;
	res.reserve(_tokens.size());
	for (size_t i = 0; i < _tokens.size(); ++i) {
		const auto found = isName(_tokens[i]) && (i == 0 || _tokens[i - 1] != ".") ? m_constants.find(_tokens[i]) : m_constants.end();
		if (found == m_constants.end()) {
			res.push_back(_tokens[i]);
			continue;
		}
		const Constant & constant = found->second;
		size_t element = 0;
		if (constant.isArray) {
			if (i + 3 >= _tokens.size() || _tokens[i + 1] != "[" || !isInteger(_tokens[i + 2]) || _tokens[i + 3] != "]") {
				res.push_back(_tokens[i]);
				continue;
			}
			element = static_cast<size_t>(_tokens[i + 2].number());
			if (element >= constant.elements.size())
				throw Unknown();
			i += 3;
		}
		const Tokens & value = constant.elements[element];
		if (value.size() == 2 && value[0] == "-") {
			res.insert(res.end(), { "(", "-", value[1], ")" });
			continue;
		}
		res.insert(res.end(), value.begin(), value.end());
	}
	return res;
}

Tokens Simplifier::_expand(const Tokens & _tokens, int _depth) const
{
	if (_depth > 16)
		throw Unknown();
	Tokens res;
	res.reserve(_tokens.size());
	for (size_t i = 0; i < _tokens.size(); ++i) {
		const auto found = isName(_tokens[i]) ? m_macros.find(_tokens[i]) : m_macros.end();
		if (found == m_macros.end() || (found->second.function && (i + 1 >= _tokens.size() || _tokens[i + 1] != "("))) {
			res.push_back(_tokens[i]);
			continue;
		}
		const Macro & macro = found->second;
		if (!macro.function) {
			const Tokens body = _expand(macro.body, _depth + 1);
			res.insert(res.end(), body.begin(), body.end());
			continue;
		}
		const size_t end = closing(_tokens, i + 1);
		std::vector<Tokens> args(1);
		int depth = 0;
		for (size_t k = i + 2; k + 1 < end; ++k) {
			const Token & token = _tokens[k];
			if (token == "(" || token == "[")
				++depth;
			else if (token == ")" || token == "]")
				--depth;
			if (depth == 0 && token == ",")
				args.emplace_back();
			else
				args.back().push_back(token);
		}
		if (args.size() != macro.params.size())
			throw Unknown();
		i = end - 1;

		// "The one of the four with this number", spelled out for drivers that want no index that varies.
		static const std::unordered_map<Token, Token, TokenHash> choices = {
			{ "MUXA", "muxA" }, { "MUXB", "muxB" }, { "MUXPM", "muxPM" }, { "MUXF", "muxF" } };
		const auto choice = choices.find(found->first);
		if (choice != choices.end() && macro.params.size() == 1) {
			const Tokens which = _constants(args[0]);
			if (which.size() == 1 && isInteger(which[0]) && which[0].number() < 4) {
				res.insert(res.end(), { choice->second, "[", which[0], "]" });
				continue;
			}
		}

		Tokens body;
		for (const Token & token : macro.body) {
			size_t param = 0;
			while (param < macro.params.size() && macro.params[param] != token)
				++param;
			if (param < macro.params.size())
				body.insert(body.end(), args[param].begin(), args[param].end());
			else
				body.push_back(token);
		}
		// What its constants rule out goes before the macros in it are looked at.
		if (!body.empty() && body[0] == "{") {
			body = _constants(body);
			Tokens left;
			if (closing(body, 0) == body.size() && _statement(body, 0, left) == body.size())
				body.swap(left);
		}
		body = _expand(body, _depth + 1);
		res.insert(res.end(), body.begin(), body.end());
	}
	return res;
}

Simplifier::Value Simplifier::_parse(const Tokens & _tokens, size_t & _at, int _level) const
{
	// 0 ||, 1 &&, 2 == !=, 3 < > <= >=, 4 a single thing
	if (_level == 4) {
		Value res;
		if (_at >= _tokens.size())
			throw Unknown();
		if (_tokens[_at] == "!") {
			++_at;
			Value inner = _parse(_tokens, _at, 4);
			if (inner.known) {
				res.known = true;
				res.value = inner.value == 0 ? 1 : 0;
				return res;
			}
			res.tokens.push_back("!");
			res.tokens.insert(res.tokens.end(), inner.tokens.begin(), inner.tokens.end());
			return res;
		}
		if (_tokens[_at] == "(") {
			const size_t end = closing(_tokens, _at);
			const bool alone = end >= _tokens.size() || _tokens[end] == "&&" || _tokens[end] == "||" || _tokens[end] == "==" ||
				_tokens[end] == "!=" || _tokens[end] == "<" || _tokens[end] == ">" || _tokens[end] == "<=" || _tokens[end] == ">=" ||
				_tokens[end] == ")";
			if (alone) {
				Value inner = _condition(Tokens(_tokens.begin() + _at + 1, _tokens.begin() + end - 1));
				_at = end;
				if (inner.known)
					return inner;
				res.tokens.push_back("(");
				res.tokens.insert(res.tokens.end(), inner.tokens.begin(), inner.tokens.end());
				res.tokens.push_back(")");
				return res;
			}
		}
		if (_tokens[_at] == "true" || _tokens[_at] == "false") {
			res.known = true;
			res.value = _tokens[_at] == "true" ? 1 : 0;
			++_at;
			return res;
		}
		// Up to the next operator of the levels above
		int depth = 0;
		for (; _at < _tokens.size(); ++_at) {
			const Token & token = _tokens[_at];
			if (depth == 0 && (token == "&&" || token == "||" || token == "==" || token == "!=" || token == "<" || token == ">" ||
				token == "<=" || token == ">="))
				break;
			if (token == "?" || token == "=" || token == "^^")
				throw Unknown();
			if (token == "(" || token == "[")
				++depth;
			else if (token == ")" || token == "]")
				--depth;
			res.tokens.push_back(token);
		}
		if (res.tokens.size() == 1 && isInteger(res.tokens[0])) {
			res.known = true;
			res.value = res.tokens[0].number();
		} else if (res.tokens.size() == 2 && res.tokens[0] == "-" && isInteger(res.tokens[1])) {
			res.known = true;
			res.value = -res.tokens[1].number();
		}
		return res;
	}

	const auto isOperator = [_level](const Token & _token) {
		switch (_level) {
		case 0: return _token == "||";
		case 1: return _token == "&&";
		case 2: return _token == "==" || _token == "!=";
		default: return _token == "<" || _token == ">" || _token == "<=" || _token == ">=";
		}
	};
	const auto number = [this](long _value) {
		m_texts.push_back(std::to_string(_value));
		return Token(m_texts.back().data(), m_texts.back().size());
	};
	const auto text = [&number](const Value & _value, bool _logical) {
		if (!_value.known)
			return _value.tokens;
		if (_logical)
			return Tokens(1, _value.value != 0 ? Token("true") : Token("false"));
		if (_value.value < 0)
			return Tokens{ "(", "-", number(-_value.value), ")" };
		return Tokens(1, number(_value.value));
	};

	Value left = _parse(_tokens, _at, _level + 1);
	while (_at < _tokens.size() && isOperator(_tokens[_at])) {
		const Token op = _tokens[_at++];
		const Value right = _parse(_tokens, _at, _level + 1);
		Value res;
		if (left.known && right.known) {
			res.known = true;
			const long a = left.value, b = right.value;
			res.value = op == "||" ? (a != 0 || b != 0) : op == "&&" ? (a != 0 && b != 0) : op == "==" ? a == b : op == "!=" ? a != b :
				op == "<" ? a < b : op == ">" ? a > b : op == "<=" ? a <= b : a >= b;
		} else if (_level <= 1 && (left.known || right.known)) {
			const Value & known = left.known ? left : right;
			const Value & other = left.known ? right : left;
			if ((known.value != 0) == (_level == 0))
				res = known;
			else
				res = other;
		} else {
			res.tokens = text(left, _level <= 1);
			res.tokens.push_back(op);
			const Tokens more = text(right, _level <= 1);
			res.tokens.insert(res.tokens.end(), more.begin(), more.end());
		}
		left = res;
	}
	return left;
}

Simplifier::Value Simplifier::_condition(const Tokens & _tokens) const
{
	Value res;
	int depth = 0;
	for (const Token & token : _tokens) {
		if (token == "(")
			++depth;
		else if (token == ")")
			--depth;
		if (depth == 0 && (token == "?" || token == "=" || token == "^^" || token == ",")) {
			res.tokens = _tokens;
			return res;
		}
	}
	size_t at = 0;
	res = _parse(_tokens, at, 0);
	if (at != _tokens.size())
		throw Unknown();
	return res;
}

// The index after the statement at _at.
size_t Simplifier::_statement(const Tokens & _tokens, size_t _at, Tokens & _out) const
{
	if (_at >= _tokens.size())
		throw Unknown();
	const Token & token = _tokens[_at];
	if (token == "{") {
		_out.push_back("{");
		size_t at = _at + 1;
		while (at < _tokens.size() && _tokens[at] != "}")
			at = _statement(_tokens, at, _out);
		if (at >= _tokens.size())
			throw Unknown();
		_out.push_back("}");
		return at + 1;
	}
	if (token == "if") {
		const size_t end = closing(_tokens, _at + 1);
		const Value value = _condition(Tokens(_tokens.begin() + _at + 2, _tokens.begin() + end - 1));
		Tokens yes, no;
		size_t at = _statement(_tokens, end, yes);
		const bool hasElse = at < _tokens.size() && _tokens[at] == "else";
		if (hasElse)
			at = _statement(_tokens, at + 1, no);
		if (value.known) {
			const Tokens & taken = value.value != 0 ? yes : no;
			if (taken.size() > 2 || (!taken.empty() && taken[0] != "{" && taken[0] != ";"))
				_out.insert(_out.end(), taken.begin(), taken.end());
			return at;
		}
		_out.insert(_out.end(), { "if", "(" });
		_out.insert(_out.end(), value.tokens.begin(), value.tokens.end());
		_out.push_back(")");
		// A brace around it, so that no 'else' finds another 'if'.
		const auto put = [&_out](const Tokens & _what) {
			const bool braced = !_what.empty() && _what[0] == "{" && closing(_what, 0) == _what.size();
			if (!braced)
				_out.push_back("{");
			_out.insert(_out.end(), _what.begin(), _what.end());
			if (!braced)
				_out.push_back("}");
		};
		put(yes);
		if (!no.empty()) {
			_out.push_back("else");
			put(no);
		}
		return at;
	}
	if (token == "for" || token == "while") {
		const size_t end = closing(_tokens, _at + 1);
		_out.insert(_out.end(), _tokens.begin() + _at, _tokens.begin() + end);
		return _statement(_tokens, end, _out);
	}
	if (token == "do" || token == "switch" || token == "else" || token == "case" || token == "default")
		throw Unknown();

	// A macro that is a statement in braces has no ';' to it.
	if (_at + 1 < _tokens.size() && _tokens[_at + 1] == "(") {
		const auto macro = m_macros.find(token);
		if (macro != m_macros.end() && macro->second.function && !macro->second.body.empty() && macro->second.body[0] == "{") {
			const size_t after = closing(_tokens, _at + 1);
			_out.insert(_out.end(), _tokens.begin() + _at, _tokens.begin() + after);
			return after;
		}
	}

	size_t end = _at;
	while (end < _tokens.size() && _tokens[end] != ";") {
		if (_tokens[end] == "{" || _tokens[end] == "}")
			throw Unknown();
		end = _tokens[end] == "(" || _tokens[end] == "[" ? closing(_tokens, end) : end + 1;
	}
	if (end >= _tokens.size())
		throw Unknown();
	if (end > _at)
		_out.insert(_out.end(), _tokens.begin() + _at, _tokens.begin() + end + 1);
	return end + 1;
}

// The source's declarations and functions.
void Simplifier::_split(const Tokens & _tokens)
{
	size_t i = 0;
	while (i < _tokens.size()) {
		if (_tokens[i] == ";") {
			++i;
			continue;
		}
		size_t at = i, paren = 0;
		bool assigned = false;
		while (at < _tokens.size() && _tokens[at] != ";" && _tokens[at] != "{") {
			if (_tokens[at] == "=")
				assigned = true;
			if (_tokens[at] == "(") {
				if (paren == 0 && !assigned && at > i && _tokens[at - 1] != "layout")
					paren = at;
				at = closing(_tokens, at);
			} else
				++at;
		}
		if (at >= _tokens.size())
			throw Unknown();
		Global global;
		if (_tokens[at] == "{") {
			if (paren == 0)
				throw Unknown();	// a struct, or a block of uniforms
			const size_t end = closing(_tokens, at);
			global.tokens.assign(_tokens.begin() + i, _tokens.begin() + at);
			if (_statement(_tokens, at, global.tokens) != end)
				throw Unknown();
			global.body = true;
			at = end - 1;
		} else
			global.tokens.assign(_tokens.begin() + i, _tokens.begin() + at + 1);
		if (paren != 0) {
			global.function = true;
			global.name = _tokens[paren - 1];
		} else if (_tokens[i] != "layout" && _tokens[i] != "precision") {
			// One name each: "type name;", "type name[2];", "type name = value;"
			size_t k = i;
			int depth = 0;
			Token name;
			bool more = false;
			for (; _tokens[k] != ";" && _tokens[k] != "="; ++k) {
				if (_tokens[k] == "[")
					++depth;
				else if (_tokens[k] == "]")
					--depth;
				else if (depth == 0 && _tokens[k] == ",")
					more = true;
				else if (depth == 0 && isName(_tokens[k]))
					name = _tokens[k];
			}
			if (!more)
				global.name = name;
		}
		m_globals.push_back(global);
		i = at + 1;
	}
}

// What main() uses, and what that uses.
void Simplifier::_use()
{
	std::unordered_multimap<Token, size_t, TokenHash> names;
	std::vector<size_t> open;
	for (size_t i = 0; i < m_globals.size(); ++i) {
		Global & global = m_globals[i];
		if (global.name.empty() || global.name == "main" || global.name == "fragColor") {
			global.used = true;
			open.push_back(i);
		} else
			names.insert({ global.name, i });
	}
	while (!open.empty()) {
		const size_t at = open.back();
		open.pop_back();
		for (const Token & token : m_globals[at].tokens) {
			if (!isName(token))
				continue;
			const auto range = names.equal_range(token);
			for (auto it = range.first; it != range.second; ++it) {
				if (!m_globals[it->second].used) {
					m_globals[it->second].used = true;
					open.push_back(it->second);
				}
			}
		}
	}
}

std::string Simplifier::run(const std::string & _source)
{
	std::string text;
	_directives(withoutComments(_source), text);
	const Tokens tokens = tokenize(text);
	_findConstants(tokens);
	// The declarations of the constants stay as they are: they are dropped when nothing uses them any more.
	Tokens expanded = _expand(tokens, 0);
	{
		Tokens res;
		int depth = 0;
		size_t from = 0;
		for (size_t i = 0; i < expanded.size(); ++i) {
			if (expanded[i] == "{" || expanded[i] == "(")
				++depth;
			else if (expanded[i] == "}" || expanded[i] == ")")
				--depth;
			if (depth != 0 || expanded[i] != "const")
				continue;
			const Tokens before = _constants(Tokens(expanded.begin() + from, expanded.begin() + i));
			res.insert(res.end(), before.begin(), before.end());
			from = i;
			while (expanded[i] != ";")
				++i;
			res.insert(res.end(), expanded.begin() + from, expanded.begin() + i + 1);
			from = i + 1;
		}
		const Tokens rest = _constants(Tokens(expanded.begin() + from, expanded.end()));
		res.insert(res.end(), rest.begin(), rest.end());
		expanded.swap(res);
	}
	_split(expanded);
	_use();

	std::string res(m_header);
	res.reserve(_source.size() / 2);
	for (const Global & global : m_globals) {
		if (!global.used)
			continue;
		const Token * before = nullptr;
		for (const Token & token : global.tokens) {
			if (before != nullptr) {
				const char a = before->back(), b = token[0];
				const bool wordA = isLetter(a) || isDigit(a) || a == '.';
				const bool wordB = isLetter(b) || isDigit(b) || b == '.';
				// "a - -b", "x. y" and the like must not grow together
				if ((wordA && wordB) || (ispunct((unsigned char)a) && a == b && a != '(' && a != ')' && a != '{' && a != '}' && a != '['
					&& a != ']' && a != ';'))
					res += ' ';
			}
			res.append(token.begin(), token.size());
			before = &token;
		}
		res += '\n';
	}
	return res;
}

} // nameless namespace

std::string glsl::simplifyShader(const std::string & _source)
{
	try {
		Simplifier simplifier;
		return simplifier.run(_source);
	} catch (const Unknown &) {
		return _source;
	}
}
