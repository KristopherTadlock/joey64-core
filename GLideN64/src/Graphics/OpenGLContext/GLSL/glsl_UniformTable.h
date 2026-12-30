#pragma once
#include <string>
#include <vector>
#include <Types.h>
#include <Graphics/OpenGLContext/GLFunctions.h>

namespace glsl {

	// The uniform values of one combiner, kept apart from the GL program they go to.
	//
	// A combiner's fragment shader asks a few dozen integer uniforms per pixel which of the RDP's modes
	// are on. Slow GPUs pay for those tests, and for the 'discard' that one of them may reach, in every
	// pixel. With the values here, CombinerProgramImpl can draw with a version of the shader that has
	// the draw's modes as constants (see fixModes), and send each version only the values it doesn't
	// have yet.
	class UniformTable
	{
	public:
		enum class Type { i1, i2, i4, f1, f2, f3, f4 };

		struct Slot {
			std::string name;
			GLint loc;
			Type type;
			u32 at;
			u32 words;
		};

		// The uniforms located while a table is current go to it, else straight to GL.
		static thread_local UniformTable * s_current;

		s32 add(const char * _name, GLint _loc, Type _type);
		void set(s32 _slot, const void * _values);

		// Which of the slots are modes of this fragment shader.
		void findModes(const std::string & _fragmentShader);
		// The modes' values as the draw needs them: also with what the values make sure of.
		void getModes(std::vector<u32> & _modes) const;
		// The fragment shader with these modes as constants.
		std::string fixModes(const std::string & _fragmentShader, const std::vector<u32> & _modes) const;

		// One GL program's copy of the values.
		struct Sent {
			std::vector<GLint> locs;
			std::vector<u32> values;
			bool any = false;
		};
		void locate(GLuint _program, Sent & _sent) const;
		// For the program the slots were located in.
		void locate(Sent & _sent) const;
		// The same, with the places found already, in the order of names()
		void located(const int * _places, Sent & _sent) const;
		std::vector<const char *> names() const;
		void send(Sent & _sent) const;

		bool changed = true;

	private:
		struct Mode {
			s32 slot;
			bool folded;	// a float mode: a constant only when it has its usual value
			f32 usual;
		};
		struct Tile {
			s32 wrap = -1, clamp = -1, wrapEn = -1, clampEn = -1, mirrorEn = -1, size = -1;
		};

		s32 _find(const char * _name) const;
		f32 _float(s32 _slot, u32 _component) const;

		std::vector<Slot> m_slots;
		std::vector<u32> m_values;
		std::vector<Mode> m_modes;
		Tile m_tiles[2];
	};
}
