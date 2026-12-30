#pragma once
#include <string>

namespace glsl {

	// A fragment shader that does the same with less text.
	//
	// Drivers without threads of their own read, translate and optimise a shader while the game waits, and what that
	// takes goes with the length of its source. The combiners' shaders have code for every mode of the RDP. Once the
	// modes are constants (UniformTable::fixModes) most of it can't be reached: this takes it out before the driver
	// sees it. Macros are expanded, branches on constants decided, and functions and variables nothing uses dropped.
	//
	// A source with something in it this doesn't know comes back as it was.
	std::string simplifyShader(const std::string & _source);
}
