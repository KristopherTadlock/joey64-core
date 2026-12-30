#pragma once
#include "glsl_CombinerProgramUniformFactory.h"
#include "glsl_UniformTable.h"

namespace glsl {

/*---------------Uniform-------------*/

// Where a uniform's value goes: GL, or the table of the combiner that has one.
struct UniformPlace {
	GLint loc = -1;
	UniformTable * table = nullptr;
	s32 slot = -1;
	void place(GLuint _program, const char * _name, UniformTable::Type _type) {
		if (_program == 0)	// there is none yet: the table finds out for each it gets (UniformTable::located)
			loc = 0;
		else
			loc = glGetUniformLocation(_program, _name);
		table = loc >= 0 ? UniformTable::s_current : nullptr;
		if (table != nullptr)
			slot = table->add(_name, loc, _type);
	}
};

struct iUniform : UniformPlace	{
	void locate(GLuint _program, const char * _name) { place(_program, _name, UniformTable::Type::i1); }
	int val = -999;
	void set(int _val, bool _force) {
		if (loc >= 0 && (_force || val != _val)) {
			val = _val;
			if (table != nullptr)
				table->set(slot, &_val);
			else
				glUniform1i(loc, _val);
		}
	}
};

struct fUniform : UniformPlace {
	void locate(GLuint _program, const char * _name) { place(_program, _name, UniformTable::Type::f1); }
	float val = -9999.9f;
	void set(float _val, bool _force) {
		if (loc >= 0 && (_force || val != _val)) {
			val = _val;
			if (table != nullptr)
				table->set(slot, &_val);
			else
				glUniform1f(loc, _val);
		}
	}
};

struct fv2Uniform : UniformPlace {
	void locate(GLuint _program, const char * _name) { place(_program, _name, UniformTable::Type::f2); }
	float val1 = -9999.9f, val2 = -9999.9f;
	void set(float _val1, float _val2, bool _force) {
		if (loc >= 0 && (_force || val1 != _val1 || val2 != _val2)) {
			val1 = _val1;
			val2 = _val2;
			const float vals[] = { _val1, _val2 };
			if (table != nullptr)
				table->set(slot, vals);
			else
				glUniform2f(loc, _val1, _val2);
		}
	}
};

struct fv3Uniform : UniformPlace {
	void locate(GLuint _program, const char * _name) { place(_program, _name, UniformTable::Type::f3); }
	float val[3];
	void set(float * _pVal, bool _force) {
		const size_t szData = sizeof(float)* 3;
		if (loc >= 0 && (_force || memcmp(val, _pVal, szData) != 0)) {
			memcpy(val, _pVal, szData);
			if (table != nullptr)
				table->set(slot, _pVal);
			else
				glUniform3fv(loc, 1, _pVal);
		}
	}
};

struct fv4Uniform : UniformPlace {
	void locate(GLuint _program, const char * _name) { place(_program, _name, UniformTable::Type::f4); }
	float val[4];
	void set(float * _pVal, bool _force) {
		const size_t szData = sizeof(float)* 4;
		if (loc >= 0 && (_force || memcmp(val, _pVal, szData) != 0)) {
			memcpy(val, _pVal, szData);
			if (table != nullptr)
				table->set(slot, _pVal);
			else
				glUniform4fv(loc, 1, _pVal);
		}
	}
};

struct iv2Uniform : UniformPlace {
	void locate(GLuint _program, const char * _name) { place(_program, _name, UniformTable::Type::i2); }
	int val1 = -999, val2 = -999;
	void set(int _val1, int _val2, bool _force) {
		if (loc >= 0 && (_force || val1 != _val1 || val2 != _val2)) {
			val1 = _val1;
			val2 = _val2;
			const int vals[] = { _val1, _val2 };
			if (table != nullptr)
				table->set(slot, vals);
			else
				glUniform2i(loc, _val1, _val2);
		}
	}
};

struct i4Uniform : UniformPlace {
	void locate(GLuint _program, const char * _name) { place(_program, _name, UniformTable::Type::i4); }
	int val0 = -999, val1 = -999, val2 = -999, val3 = -999;
	void set(int _val0, int _val1, int _val2, int _val3, bool _force) {
		if (loc < 0)
			return;
		if (_force || _val0 != val0 || _val1 != val1 || _val2 != val2 || _val3 != val3) {
			val0 = _val0;
			val1 = _val1;
			val2 = _val2;
			val3 = _val3;
			const int vals[] = { val0, val1, val2, val3 };
			if (table != nullptr)
				table->set(slot, vals);
			else
				glUniform4i(loc, val0, val1, val2, val3);
		}
	}
};

#define LocateUniform(A) \
A.locate(_program, #A);

class CombinerProgramUniformFactoryCommon : public CombinerProgramUniformFactory
{
public:
	CombinerProgramUniformFactoryCommon(const opengl::GLInfo & _glInfo);

private:
	void _addNoiseSeed(GLuint _program, UniformGroups &_uniforms) const override;

	void _addScreenSpaceTriangleInfo(GLuint _program, UniformGroups &_uniforms) const override;

	void _addRasterInfo(GLuint _program, UniformGroups &_uniforms) const override;

	void _addViewportInfo(GLuint _program, UniformGroups &_uniforms) const override;

	void _addDepthTex(GLuint _program, UniformGroups &_uniforms) const override;

	void _addDepthScale(GLuint _program, UniformGroups &_uniforms) const override;

	void _addTextures(GLuint _program, UniformGroups &_uniforms) const override;

	void _addMSAATextures(GLuint _program, UniformGroups &_uniforms) const override;

	void _addFrameBufferInfo(GLuint _program, UniformGroups &_uniforms) const override;

	void _addTextureFetchMode(GLuint _program, UniformGroups &_uniforms) const override;

	void _addTexturePersp(GLuint _program, UniformGroups &_uniforms) const override;

	void _addFog(GLuint _program, UniformGroups &_uniforms) const override;

	void _addBlendMode1Cycle(GLuint _program, UniformGroups &_uniforms) const override;

	void _addBlendMode2Cycle(GLuint _program, UniformGroups &_uniforms) const override;

	void _addBlendCvg(GLuint _program, UniformGroups &_uniforms) const override;

	void _addDitherMode(GLuint _program, UniformGroups &_uniforms) const override;

	void _addScreenScale(GLuint _program, UniformGroups &_uniforms) const override;

	void _addAlphaTestInfo(GLuint _program, UniformGroups &_uniforms) const override;

	void _addZLutTexture(GLuint _program, UniformGroups &_uniforms) const override;

	void _addDepthInfo(GLuint _program, UniformGroups &_uniforms) const override;

	void _addDepthSource(GLuint _program, UniformGroups &_uniforms) const override;

	void _addRenderTarget(GLuint _program, UniformGroups &_uniforms) const override;

	void _addClampMode(GLuint _program, UniformGroups &_uniforms) const override;

	void _addPolygonOffset(GLuint _program, UniformGroups &_uniforms) const override;

	void _addScreenCoordsScale(GLuint _program, UniformGroups &_uniforms) const override;

	void _addColors(GLuint _program, UniformGroups &_uniforms) const override;

	void _addRectColor(GLuint _program, UniformGroups &_uniforms) const override;

	void _addLights(GLuint _program, UniformGroups &_uniforms) const override;
};

}
