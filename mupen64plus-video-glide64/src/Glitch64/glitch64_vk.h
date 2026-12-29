#ifndef GLITCH64_VK_H
#define GLITCH64_VK_H
/* parallel-n64's Glitch64 also draws through a Vulkan renderer; Joey64's
 * is OpenGL ES 3 only, so its hooks are empty here. */
#define glitch64_vulkan 0
#define GLITCH64_VK(call) do { } while (0)
#define GLITCH64_VK_RETURN(call) do { } while (0)
/* the shared combiner program built at load and drawing each combiner
 * until its own program is ready: set before the window opens */
extern int glitch64_shared_shader;
#endif
