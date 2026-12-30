#pragma once
#include <glsm/glbg.h>
#include <memory>
#include <vector>
#include <Graphics/CombinerProgram.h>
#include <Graphics/ObjectHandle.h>
#include <Graphics/OpenGLContext/GLFunctions.h>
#include "glsl_CombinerInputs.h"
#include "glsl_UniformTable.h"

namespace opengl {
	class CachedUseProgram;
}

namespace glsl {

	class UniformGroup {
	public:
		virtual ~UniformGroup() {}
		virtual void update(bool _force) = 0;
	};

	typedef std::vector< std::unique_ptr<UniformGroup> > UniformGroups;

	// Makes a combiner's fragment shader again, with some of its uniforms as constants.
	class FixedProgramSource {
	public:
		virtual ~FixedProgramSource() {}
		virtual bool getFragmentShader(const CombinerKey & _key, const CombinerInputs & _inputs, std::string & _source) = 0;
		virtual GLuint createFixedProgram(const CombinerKey & _key, const CombinerInputs & _inputs, const std::string & _source) = 0;
		// The same on a thread of its own (glsm/glbg.h)
		virtual glbg_job * startFixedProgram(const CombinerKey & _key, const CombinerInputs & _inputs, const std::string & _source,
			const std::vector<const char *> & _uniforms) = 0;
		// Called once a draw: may this draw make a new program?
		static FixedProgramSource * s_source;
	};

	class CombinerProgramImpl : public graphics::CombinerProgram
	{
	public:
		CombinerProgramImpl(const CombinerKey & _key,
			GLuint _program,
			opengl::CachedUseProgram * _useProgram,
			const CombinerInputs & _inputs,
			UniformGroups && _uniforms,
			std::unique_ptr<UniformTable> _table);
		~CombinerProgramImpl();

		void activate() override;
		void update(bool _force) override;
		const CombinerKey & getKey() const override;

		bool usesTexture() const override;
		bool usesTile(u32 _t) const override;
		bool usesShade() const override;
		bool usesLOD() const override;
		bool usesHwLighting() const override;

		bool getBinaryForm(std::vector<char> & _buffer) override;

	private:
		bool m_bNeedUpdate;
		CombinerKey m_key;
		graphics::ObjectHandle m_program;
		opengl::CachedUseProgram * m_useProgram;
		CombinerInputs m_inputs;
		UniformGroups m_uniforms;

		// The program with its uniforms, and its versions with the modes as constants.
		struct Version {
			graphics::ObjectHandle program;
			UniformTable::Sent sent;
			std::vector<u32> modes;
			u32 draws = 0;
			bool failed = false;
			glbg_job * job = nullptr;	// it is being made
		};
		Version * _version();
		void _makeVersion(Version & _version);

		std::unique_ptr<UniformTable> m_table;
		Version m_general;
		std::vector< std::unique_ptr<Version> > m_versions;
		Version * m_pVersion;
		std::vector<u32> m_modes;
		std::string m_source;
		bool m_canFix;
	};

}
