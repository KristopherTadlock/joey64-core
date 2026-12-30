#pragma once
#include <string>
#include <sstream>
#include <vector>
#include <Graphics/OpenGLContext/GLFunctions.h>

namespace glsl {

	struct Utils {
		static void listAttributes(bool _rect, bool _textures, std::vector<const char *> & _names, std::vector<unsigned> & _indices);
		static void locateAttributes(GLuint _program, bool _rect, bool _textures);
		static bool checkShaderCompileStatus(GLuint obj);
		static bool checkProgramLinkStatus(GLuint obj, bool _force = false);
		static void logErrorShader(GLenum _shaderType, const std::string & _strShader);
		static GLuint createRectShaderProgram(const char * _strVertex, const char * _strFragment);

		template <typename T>
		static std::string to_string(T value)
		{
#ifdef OS_ANDROID
			std::ostringstream os ;
			os << value ;
			return os.str() ;
#else
			return std::to_string(value);
#endif
		}
	};
}
