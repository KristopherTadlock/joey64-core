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
		virtual glbg_job * startFixedProgram(const CombinerKey & _key, const CombinerInputs & _inputs, glbg_writer _write, void * _recipe,
			const std::vector<const char *> & _uniforms, glbg_rank _rank) = 0;
		// Called once a draw: may this draw make a new program?
		static FixedProgramSource * s_source;
	};

	class CombinerProgramImpl : public graphics::CombinerProgram
	{
	public:
		// Without a _program (0), each is made when a draw needs it, by the threads of glsm/glbg.h.
		CombinerProgramImpl(const CombinerKey & _key,
			GLuint _program,
			opengl::CachedUseProgram * _useProgram,
			const CombinerInputs & _inputs,
			UniformGroups && _uniforms,
			std::unique_ptr<UniformTable> _table,
			const std::string & _source = std::string());
		~CombinerProgramImpl();

		void activate() override;
		void update(bool _force) override;
		bool isReady() const override;
		void makeReady() override;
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
			~Version();
		};
		Version * _version();
		Version * _find();
		void _start(Version & _version, glbg_rank _rank);
		// Takes the program when it is there by now.
		void _take(Version & _version);

		std::shared_ptr<UniformTable> m_table;
		Version m_general;
		std::vector< std::unique_ptr<Version> > m_versions;
		Version * m_pVersion;	// none: m_pWanted isn't there yet
		Version * m_pWanted;
		std::vector<u32> m_modes;
		std::shared_ptr<const std::string> m_source;
		bool m_canFix;
		const bool m_deferred;
	};

}
