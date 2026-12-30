/* Written by glq_gen.py. Do not edit. */
struct a_glActiveTexture {
   GLenum texture;
};
static void x_glActiveTexture(const void *p)
{
   const struct a_glActiveTexture *a = (const struct a_glActiveTexture*)p;
   (void)a;
   glActiveTexture(a->texture);
}
void glq_glActiveTexture(GLenum texture)
{
   struct a_glActiveTexture *a;
   if (!glq_on)
   {
      glActiveTexture(texture);
      return;
   }
   a = (struct a_glActiveTexture*)glq_add(x_glActiveTexture, sizeof(*a));
   a->texture = texture;
   glq_commit();
}

struct a_glAttachShader {
   GLuint program;
   GLuint shader;
};
static void x_glAttachShader(const void *p)
{
   const struct a_glAttachShader *a = (const struct a_glAttachShader*)p;
   (void)a;
   glAttachShader(a->program, a->shader);
}
void glq_glAttachShader(GLuint program, GLuint shader)
{
   struct a_glAttachShader *a;
   if (!glq_on)
   {
      glAttachShader(program, shader);
      return;
   }
   a = (struct a_glAttachShader*)glq_add(x_glAttachShader, sizeof(*a));
   a->program = program;
   a->shader = shader;
   glq_commit();
}

struct a_glBeginQuery {
   GLenum target;
   GLuint id;
};
static void x_glBeginQuery(const void *p)
{
   const struct a_glBeginQuery *a = (const struct a_glBeginQuery*)p;
   (void)a;
   glBeginQuery(a->target, a->id);
}
void glq_glBeginQuery(GLenum target, GLuint id)
{
   struct a_glBeginQuery *a;
   if (!glq_on)
   {
      glBeginQuery(target, id);
      return;
   }
   a = (struct a_glBeginQuery*)glq_add(x_glBeginQuery, sizeof(*a));
   a->target = target;
   a->id = id;
   glq_commit();
}

struct s_glBindAttribLocation {
   GLuint program;
   GLuint index;
   const GLchar * name;
};
static void y_glBindAttribLocation(void *p)
{
   struct s_glBindAttribLocation *a = (struct s_glBindAttribLocation*)p;
   (void)a;
   glBindAttribLocation(a->program, a->index, a->name);
}
void glq_glBindAttribLocation(GLuint program, GLuint index, const GLchar * name)
{
   struct s_glBindAttribLocation a;
   if (!glq_on)
   {
      glBindAttribLocation(program, index, name);
      return;
   }
   a.program = program;
   a.index = index;
   a.name = name;
   glq_call(y_glBindAttribLocation, &a, "glBindAttribLocation");
}

struct a_glBindBufferBase {
   GLenum target;
   GLuint index;
   GLuint buffer;
};
static void x_glBindBufferBase(const void *p)
{
   const struct a_glBindBufferBase *a = (const struct a_glBindBufferBase*)p;
   (void)a;
   glBindBufferBase(a->target, a->index, a->buffer);
}
void glq_glBindBufferBase(GLenum target, GLuint index, GLuint buffer)
{
   struct a_glBindBufferBase *a;
   if (!glq_on)
   {
      glBindBufferBase(target, index, buffer);
      return;
   }
   a = (struct a_glBindBufferBase*)glq_add(x_glBindBufferBase, sizeof(*a));
   a->target = target;
   a->index = index;
   a->buffer = buffer;
   glq_commit();
}

struct a_glBindFramebuffer {
   GLenum target;
   GLuint framebuffer;
};
static void x_glBindFramebuffer(const void *p)
{
   const struct a_glBindFramebuffer *a = (const struct a_glBindFramebuffer*)p;
   (void)a;
   glBindFramebuffer(a->target, a->framebuffer);
}
void glq_glBindFramebuffer(GLenum target, GLuint framebuffer)
{
   struct a_glBindFramebuffer *a;
   if (!glq_on)
   {
      glBindFramebuffer(target, framebuffer);
      return;
   }
   a = (struct a_glBindFramebuffer*)glq_add(x_glBindFramebuffer, sizeof(*a));
   a->target = target;
   a->framebuffer = framebuffer;
   glq_commit();
}

struct a_glBindImageTexture {
   GLuint unit;
   GLuint texture;
   GLint level;
   GLboolean layered;
   GLint layer;
   GLenum access;
   GLenum format;
};
static void x_glBindImageTexture(const void *p)
{
   const struct a_glBindImageTexture *a = (const struct a_glBindImageTexture*)p;
   (void)a;
   glBindImageTexture(a->unit, a->texture, a->level, a->layered, a->layer, a->access, a->format);
}
void glq_glBindImageTexture(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format)
{
   struct a_glBindImageTexture *a;
   if (!glq_on)
   {
      glBindImageTexture(unit, texture, level, layered, layer, access, format);
      return;
   }
   a = (struct a_glBindImageTexture*)glq_add(x_glBindImageTexture, sizeof(*a));
   a->unit = unit;
   a->texture = texture;
   a->level = level;
   a->layered = layered;
   a->layer = layer;
   a->access = access;
   a->format = format;
   glq_commit();
}

struct a_glBindRenderbuffer {
   GLenum target;
   GLuint renderbuffer;
};
static void x_glBindRenderbuffer(const void *p)
{
   const struct a_glBindRenderbuffer *a = (const struct a_glBindRenderbuffer*)p;
   (void)a;
   glBindRenderbuffer(a->target, a->renderbuffer);
}
void glq_glBindRenderbuffer(GLenum target, GLuint renderbuffer)
{
   struct a_glBindRenderbuffer *a;
   if (!glq_on)
   {
      glBindRenderbuffer(target, renderbuffer);
      return;
   }
   a = (struct a_glBindRenderbuffer*)glq_add(x_glBindRenderbuffer, sizeof(*a));
   a->target = target;
   a->renderbuffer = renderbuffer;
   glq_commit();
}

struct a_glBindSampler {
   GLuint unit;
   GLuint sampler;
};
static void x_glBindSampler(const void *p)
{
   const struct a_glBindSampler *a = (const struct a_glBindSampler*)p;
   (void)a;
   glBindSampler(a->unit, a->sampler);
}
void glq_glBindSampler(GLuint unit, GLuint sampler)
{
   struct a_glBindSampler *a;
   if (!glq_on)
   {
      glBindSampler(unit, sampler);
      return;
   }
   a = (struct a_glBindSampler*)glq_add(x_glBindSampler, sizeof(*a));
   a->unit = unit;
   a->sampler = sampler;
   glq_commit();
}

struct a_glBindTexture {
   GLenum target;
   GLuint texture;
};
static void x_glBindTexture(const void *p)
{
   const struct a_glBindTexture *a = (const struct a_glBindTexture*)p;
   (void)a;
   glBindTexture(a->target, a->texture);
}
void glq_glBindTexture(GLenum target, GLuint texture)
{
   struct a_glBindTexture *a;
   if (!glq_on)
   {
      glBindTexture(target, texture);
      return;
   }
   a = (struct a_glBindTexture*)glq_add(x_glBindTexture, sizeof(*a));
   a->target = target;
   a->texture = texture;
   glq_commit();
}

struct a_glBlendColor {
   GLfloat red;
   GLfloat green;
   GLfloat blue;
   GLfloat alpha;
};
static void x_glBlendColor(const void *p)
{
   const struct a_glBlendColor *a = (const struct a_glBlendColor*)p;
   (void)a;
   glBlendColor(a->red, a->green, a->blue, a->alpha);
}
void glq_glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
   struct a_glBlendColor *a;
   if (!glq_on)
   {
      glBlendColor(red, green, blue, alpha);
      return;
   }
   a = (struct a_glBlendColor*)glq_add(x_glBlendColor, sizeof(*a));
   a->red = red;
   a->green = green;
   a->blue = blue;
   a->alpha = alpha;
   glq_commit();
}

struct a_glBlendEquation {
   GLenum mode;
};
static void x_glBlendEquation(const void *p)
{
   const struct a_glBlendEquation *a = (const struct a_glBlendEquation*)p;
   (void)a;
   glBlendEquation(a->mode);
}
void glq_glBlendEquation(GLenum mode)
{
   struct a_glBlendEquation *a;
   if (!glq_on)
   {
      glBlendEquation(mode);
      return;
   }
   a = (struct a_glBlendEquation*)glq_add(x_glBlendEquation, sizeof(*a));
   a->mode = mode;
   glq_commit();
}

struct a_glBlendEquationSeparate {
   GLenum modeRGB;
   GLenum modeAlpha;
};
static void x_glBlendEquationSeparate(const void *p)
{
   const struct a_glBlendEquationSeparate *a = (const struct a_glBlendEquationSeparate*)p;
   (void)a;
   glBlendEquationSeparate(a->modeRGB, a->modeAlpha);
}
void glq_glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha)
{
   struct a_glBlendEquationSeparate *a;
   if (!glq_on)
   {
      glBlendEquationSeparate(modeRGB, modeAlpha);
      return;
   }
   a = (struct a_glBlendEquationSeparate*)glq_add(x_glBlendEquationSeparate, sizeof(*a));
   a->modeRGB = modeRGB;
   a->modeAlpha = modeAlpha;
   glq_commit();
}

struct a_glBlendFunc {
   GLenum sfactor;
   GLenum dfactor;
};
static void x_glBlendFunc(const void *p)
{
   const struct a_glBlendFunc *a = (const struct a_glBlendFunc*)p;
   (void)a;
   glBlendFunc(a->sfactor, a->dfactor);
}
void glq_glBlendFunc(GLenum sfactor, GLenum dfactor)
{
   struct a_glBlendFunc *a;
   if (!glq_on)
   {
      glBlendFunc(sfactor, dfactor);
      return;
   }
   a = (struct a_glBlendFunc*)glq_add(x_glBlendFunc, sizeof(*a));
   a->sfactor = sfactor;
   a->dfactor = dfactor;
   glq_commit();
}

struct a_glBlendFuncSeparate {
   GLenum sfactorRGB;
   GLenum dfactorRGB;
   GLenum sfactorAlpha;
   GLenum dfactorAlpha;
};
static void x_glBlendFuncSeparate(const void *p)
{
   const struct a_glBlendFuncSeparate *a = (const struct a_glBlendFuncSeparate*)p;
   (void)a;
   glBlendFuncSeparate(a->sfactorRGB, a->dfactorRGB, a->sfactorAlpha, a->dfactorAlpha);
}
void glq_glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha)
{
   struct a_glBlendFuncSeparate *a;
   if (!glq_on)
   {
      glBlendFuncSeparate(sfactorRGB, dfactorRGB, sfactorAlpha, dfactorAlpha);
      return;
   }
   a = (struct a_glBlendFuncSeparate*)glq_add(x_glBlendFuncSeparate, sizeof(*a));
   a->sfactorRGB = sfactorRGB;
   a->dfactorRGB = dfactorRGB;
   a->sfactorAlpha = sfactorAlpha;
   a->dfactorAlpha = dfactorAlpha;
   glq_commit();
}

struct a_glBlitFramebuffer {
   GLint srcX0;
   GLint srcY0;
   GLint srcX1;
   GLint srcY1;
   GLint dstX0;
   GLint dstY0;
   GLint dstX1;
   GLint dstY1;
   GLbitfield mask;
   GLenum filter;
};
static void x_glBlitFramebuffer(const void *p)
{
   const struct a_glBlitFramebuffer *a = (const struct a_glBlitFramebuffer*)p;
   (void)a;
   glBlitFramebuffer(a->srcX0, a->srcY0, a->srcX1, a->srcY1, a->dstX0, a->dstY0, a->dstX1, a->dstY1, a->mask, a->filter);
}
void glq_glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)
{
   struct a_glBlitFramebuffer *a;
   if (!glq_on)
   {
      glBlitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
      return;
   }
   a = (struct a_glBlitFramebuffer*)glq_add(x_glBlitFramebuffer, sizeof(*a));
   a->srcX0 = srcX0;
   a->srcY0 = srcY0;
   a->srcX1 = srcX1;
   a->srcY1 = srcY1;
   a->dstX0 = dstX0;
   a->dstY0 = dstY0;
   a->dstX1 = dstX1;
   a->dstY1 = dstY1;
   a->mask = mask;
   a->filter = filter;
   glq_commit();
}

struct s_glCheckFramebufferStatus {
   GLenum target;
   GLenum result;
};
static void y_glCheckFramebufferStatus(void *p)
{
   struct s_glCheckFramebufferStatus *a = (struct s_glCheckFramebufferStatus*)p;
   (void)a;
   a->result = glCheckFramebufferStatus(a->target);
}
GLenum glq_glCheckFramebufferStatus(GLenum target)
{
   struct s_glCheckFramebufferStatus a;
   if (!glq_on)
   {
      return glCheckFramebufferStatus(target);
   }
   a.target = target;
   glq_call(y_glCheckFramebufferStatus, &a, "glCheckFramebufferStatus");
   return a.result;
}

struct a_glClear {
   GLbitfield mask;
};
static void x_glClear(const void *p)
{
   const struct a_glClear *a = (const struct a_glClear*)p;
   (void)a;
   glClear(a->mask);
}
void glq_glClear(GLbitfield mask)
{
   struct a_glClear *a;
   if (!glq_on)
   {
      glClear(mask);
      return;
   }
   a = (struct a_glClear*)glq_add(x_glClear, sizeof(*a));
   a->mask = mask;
   glq_commit();
}

struct a_glClearBufferfi {
   GLenum buffer;
   GLint drawbuffer;
   GLfloat depth;
   GLint stencil;
};
static void x_glClearBufferfi(const void *p)
{
   const struct a_glClearBufferfi *a = (const struct a_glClearBufferfi*)p;
   (void)a;
   glClearBufferfi(a->buffer, a->drawbuffer, a->depth, a->stencil);
}
void glq_glClearBufferfi(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil)
{
   struct a_glClearBufferfi *a;
   if (!glq_on)
   {
      glClearBufferfi(buffer, drawbuffer, depth, stencil);
      return;
   }
   a = (struct a_glClearBufferfi*)glq_add(x_glClearBufferfi, sizeof(*a));
   a->buffer = buffer;
   a->drawbuffer = drawbuffer;
   a->depth = depth;
   a->stencil = stencil;
   glq_commit();
}

struct a_glClearBufferfv {
   GLenum buffer;
   GLint drawbuffer;
   const GLfloat * value;
};
static void x_glClearBufferfv(const void *p)
{
   const struct a_glClearBufferfv *a = (const struct a_glClearBufferfv*)p;
   (void)a;
   glClearBufferfv(a->buffer, a->drawbuffer, (const void*)(a + 1));
}
void glq_glClearBufferfv(GLenum buffer, GLint drawbuffer, const GLfloat * value)
{
   struct a_glClearBufferfv *a;
   if (!glq_on)
   {
      glClearBufferfv(buffer, drawbuffer, value);
      return;
   }
   {
      const size_t bytes = buffer == GL_DEPTH ? 4 : 16;
      a = (struct a_glClearBufferfv*)glq_add(x_glClearBufferfv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->buffer = buffer;
   a->drawbuffer = drawbuffer;
   glq_commit();
}

struct a_glClearColor {
   GLfloat red;
   GLfloat green;
   GLfloat blue;
   GLfloat alpha;
};
static void x_glClearColor(const void *p)
{
   const struct a_glClearColor *a = (const struct a_glClearColor*)p;
   (void)a;
   glClearColor(a->red, a->green, a->blue, a->alpha);
}
void glq_glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
   struct a_glClearColor *a;
   if (!glq_on)
   {
      glClearColor(red, green, blue, alpha);
      return;
   }
   a = (struct a_glClearColor*)glq_add(x_glClearColor, sizeof(*a));
   a->red = red;
   a->green = green;
   a->blue = blue;
   a->alpha = alpha;
   glq_commit();
}

struct a_glClearDepthf {
   GLfloat d;
};
static void x_glClearDepthf(const void *p)
{
   const struct a_glClearDepthf *a = (const struct a_glClearDepthf*)p;
   (void)a;
   glClearDepthf(a->d);
}
void glq_glClearDepthf(GLfloat d)
{
   struct a_glClearDepthf *a;
   if (!glq_on)
   {
      glClearDepthf(d);
      return;
   }
   a = (struct a_glClearDepthf*)glq_add(x_glClearDepthf, sizeof(*a));
   a->d = d;
   glq_commit();
}

struct s_glClientWaitSync {
   GLsync sync;
   GLbitfield flags;
   GLuint64 timeout;
   GLenum result;
};
static void y_glClientWaitSync(void *p)
{
   struct s_glClientWaitSync *a = (struct s_glClientWaitSync*)p;
   (void)a;
   a->result = glClientWaitSync(a->sync, a->flags, a->timeout);
}
GLenum glq_glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
{
   struct s_glClientWaitSync a;
   if (!glq_on)
   {
      return glClientWaitSync(sync, flags, timeout);
   }
   a.sync = sync;
   a.flags = flags;
   a.timeout = timeout;
   glq_call(y_glClientWaitSync, &a, "glClientWaitSync");
   return a.result;
}

struct a_glColorMask {
   GLboolean red;
   GLboolean green;
   GLboolean blue;
   GLboolean alpha;
};
static void x_glColorMask(const void *p)
{
   const struct a_glColorMask *a = (const struct a_glColorMask*)p;
   (void)a;
   glColorMask(a->red, a->green, a->blue, a->alpha);
}
void glq_glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
{
   struct a_glColorMask *a;
   if (!glq_on)
   {
      glColorMask(red, green, blue, alpha);
      return;
   }
   a = (struct a_glColorMask*)glq_add(x_glColorMask, sizeof(*a));
   a->red = red;
   a->green = green;
   a->blue = blue;
   a->alpha = alpha;
   glq_commit();
}

struct a_glCompileShader {
   GLuint shader;
};
static void x_glCompileShader(const void *p)
{
   const struct a_glCompileShader *a = (const struct a_glCompileShader*)p;
   (void)a;
   glCompileShader(a->shader);
}
void glq_glCompileShader(GLuint shader)
{
   struct a_glCompileShader *a;
   if (!glq_on)
   {
      glCompileShader(shader);
      return;
   }
   a = (struct a_glCompileShader*)glq_add(x_glCompileShader, sizeof(*a));
   a->shader = shader;
   glq_commit();
}

struct s_glCompressedTexImage2D {
   GLenum target;
   GLint level;
   GLenum internalformat;
   GLsizei width;
   GLsizei height;
   GLint border;
   GLsizei imageSize;
   const void * data;
};
static void y_glCompressedTexImage2D(void *p)
{
   struct s_glCompressedTexImage2D *a = (struct s_glCompressedTexImage2D*)p;
   (void)a;
   glCompressedTexImage2D(a->target, a->level, a->internalformat, a->width, a->height, a->border, a->imageSize, a->data);
}
void glq_glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void * data)
{
   struct s_glCompressedTexImage2D a;
   if (!glq_on)
   {
      glCompressedTexImage2D(target, level, internalformat, width, height, border, imageSize, data);
      return;
   }
   a.target = target;
   a.level = level;
   a.internalformat = internalformat;
   a.width = width;
   a.height = height;
   a.border = border;
   a.imageSize = imageSize;
   a.data = data;
   glq_call(y_glCompressedTexImage2D, &a, "glCompressedTexImage2D");
}

struct s_glCreateProgram {
   GLuint result;
};
static void y_glCreateProgram(void *p)
{
   struct s_glCreateProgram *a = (struct s_glCreateProgram*)p;
   (void)a;
   a->result = glCreateProgram();
}
GLuint glq_glCreateProgram(void)
{
   struct s_glCreateProgram a;
   if (!glq_on)
   {
      return glCreateProgram();
   }
   glq_call(y_glCreateProgram, &a, "glCreateProgram");
   return a.result;
}

struct s_glCreateShader {
   GLenum type;
   GLuint result;
};
static void y_glCreateShader(void *p)
{
   struct s_glCreateShader *a = (struct s_glCreateShader*)p;
   (void)a;
   a->result = glCreateShader(a->type);
}
GLuint glq_glCreateShader(GLenum type)
{
   struct s_glCreateShader a;
   if (!glq_on)
   {
      return glCreateShader(type);
   }
   a.type = type;
   glq_call(y_glCreateShader, &a, "glCreateShader");
   return a.result;
}

struct a_glCullFace {
   GLenum mode;
};
static void x_glCullFace(const void *p)
{
   const struct a_glCullFace *a = (const struct a_glCullFace*)p;
   (void)a;
   glCullFace(a->mode);
}
void glq_glCullFace(GLenum mode)
{
   struct a_glCullFace *a;
   if (!glq_on)
   {
      glCullFace(mode);
      return;
   }
   a = (struct a_glCullFace*)glq_add(x_glCullFace, sizeof(*a));
   a->mode = mode;
   glq_commit();
}

struct a_glDeleteBuffers {
   GLsizei n;
   const GLuint * buffers;
};
static void x_glDeleteBuffers(const void *p)
{
   const struct a_glDeleteBuffers *a = (const struct a_glDeleteBuffers*)p;
   (void)a;
   glDeleteBuffers(a->n, (const void*)(a + 1));
}
void glq_glDeleteBuffers(GLsizei n, const GLuint * buffers)
{
   struct a_glDeleteBuffers *a;
   if (!glq_on)
   {
      glDeleteBuffers(n, buffers);
      return;
   }
   {
      const size_t bytes = n * 4;
      a = (struct a_glDeleteBuffers*)glq_add(x_glDeleteBuffers, sizeof(*a) + bytes);
      memcpy(a + 1, buffers, bytes);
   }
   a->n = n;
   glq_commit();
}

struct a_glDeleteFramebuffers {
   GLsizei n;
   const GLuint * framebuffers;
};
static void x_glDeleteFramebuffers(const void *p)
{
   const struct a_glDeleteFramebuffers *a = (const struct a_glDeleteFramebuffers*)p;
   (void)a;
   glDeleteFramebuffers(a->n, (const void*)(a + 1));
}
void glq_glDeleteFramebuffers(GLsizei n, const GLuint * framebuffers)
{
   struct a_glDeleteFramebuffers *a;
   if (!glq_on)
   {
      glDeleteFramebuffers(n, framebuffers);
      return;
   }
   {
      const size_t bytes = n * 4;
      a = (struct a_glDeleteFramebuffers*)glq_add(x_glDeleteFramebuffers, sizeof(*a) + bytes);
      memcpy(a + 1, framebuffers, bytes);
   }
   a->n = n;
   glq_commit();
}

struct a_glDeleteProgram {
   GLuint program;
};
static void x_glDeleteProgram(const void *p)
{
   const struct a_glDeleteProgram *a = (const struct a_glDeleteProgram*)p;
   (void)a;
   glDeleteProgram(a->program);
}
void glq_glDeleteProgram(GLuint program)
{
   struct a_glDeleteProgram *a;
   if (!glq_on)
   {
      glDeleteProgram(program);
      return;
   }
   a = (struct a_glDeleteProgram*)glq_add(x_glDeleteProgram, sizeof(*a));
   a->program = program;
   glq_commit();
}

struct a_glDeleteQueries {
   GLsizei n;
   const GLuint * ids;
};
static void x_glDeleteQueries(const void *p)
{
   const struct a_glDeleteQueries *a = (const struct a_glDeleteQueries*)p;
   (void)a;
   glDeleteQueries(a->n, (const void*)(a + 1));
}
void glq_glDeleteQueries(GLsizei n, const GLuint * ids)
{
   struct a_glDeleteQueries *a;
   if (!glq_on)
   {
      glDeleteQueries(n, ids);
      return;
   }
   {
      const size_t bytes = n * 4;
      a = (struct a_glDeleteQueries*)glq_add(x_glDeleteQueries, sizeof(*a) + bytes);
      memcpy(a + 1, ids, bytes);
   }
   a->n = n;
   glq_commit();
}

struct a_glDeleteRenderbuffers {
   GLsizei n;
   const GLuint * renderbuffers;
};
static void x_glDeleteRenderbuffers(const void *p)
{
   const struct a_glDeleteRenderbuffers *a = (const struct a_glDeleteRenderbuffers*)p;
   (void)a;
   glDeleteRenderbuffers(a->n, (const void*)(a + 1));
}
void glq_glDeleteRenderbuffers(GLsizei n, const GLuint * renderbuffers)
{
   struct a_glDeleteRenderbuffers *a;
   if (!glq_on)
   {
      glDeleteRenderbuffers(n, renderbuffers);
      return;
   }
   {
      const size_t bytes = n * 4;
      a = (struct a_glDeleteRenderbuffers*)glq_add(x_glDeleteRenderbuffers, sizeof(*a) + bytes);
      memcpy(a + 1, renderbuffers, bytes);
   }
   a->n = n;
   glq_commit();
}

struct a_glDeleteShader {
   GLuint shader;
};
static void x_glDeleteShader(const void *p)
{
   const struct a_glDeleteShader *a = (const struct a_glDeleteShader*)p;
   (void)a;
   glDeleteShader(a->shader);
}
void glq_glDeleteShader(GLuint shader)
{
   struct a_glDeleteShader *a;
   if (!glq_on)
   {
      glDeleteShader(shader);
      return;
   }
   a = (struct a_glDeleteShader*)glq_add(x_glDeleteShader, sizeof(*a));
   a->shader = shader;
   glq_commit();
}

struct a_glDeleteSync {
   GLsync sync;
};
static void x_glDeleteSync(const void *p)
{
   const struct a_glDeleteSync *a = (const struct a_glDeleteSync*)p;
   (void)a;
   glDeleteSync(a->sync);
}
void glq_glDeleteSync(GLsync sync)
{
   struct a_glDeleteSync *a;
   if (!glq_on)
   {
      glDeleteSync(sync);
      return;
   }
   a = (struct a_glDeleteSync*)glq_add(x_glDeleteSync, sizeof(*a));
   a->sync = sync;
   glq_commit();
}

struct a_glDeleteTextures {
   GLsizei n;
   const GLuint * textures;
};
static void x_glDeleteTextures(const void *p)
{
   const struct a_glDeleteTextures *a = (const struct a_glDeleteTextures*)p;
   (void)a;
   glDeleteTextures(a->n, (const void*)(a + 1));
}
void glq_glDeleteTextures(GLsizei n, const GLuint * textures)
{
   struct a_glDeleteTextures *a;
   if (!glq_on)
   {
      glDeleteTextures(n, textures);
      return;
   }
   {
      const size_t bytes = n * 4;
      a = (struct a_glDeleteTextures*)glq_add(x_glDeleteTextures, sizeof(*a) + bytes);
      memcpy(a + 1, textures, bytes);
   }
   a->n = n;
   glq_commit();
}

struct a_glDeleteVertexArrays {
   GLsizei n;
   const GLuint * arrays;
};
static void x_glDeleteVertexArrays(const void *p)
{
   const struct a_glDeleteVertexArrays *a = (const struct a_glDeleteVertexArrays*)p;
   (void)a;
   glDeleteVertexArrays(a->n, (const void*)(a + 1));
}
void glq_glDeleteVertexArrays(GLsizei n, const GLuint * arrays)
{
   struct a_glDeleteVertexArrays *a;
   if (!glq_on)
   {
      glDeleteVertexArrays(n, arrays);
      return;
   }
   {
      const size_t bytes = n * 4;
      a = (struct a_glDeleteVertexArrays*)glq_add(x_glDeleteVertexArrays, sizeof(*a) + bytes);
      memcpy(a + 1, arrays, bytes);
   }
   a->n = n;
   glq_commit();
}

struct a_glDepthFunc {
   GLenum func;
};
static void x_glDepthFunc(const void *p)
{
   const struct a_glDepthFunc *a = (const struct a_glDepthFunc*)p;
   (void)a;
   glDepthFunc(a->func);
}
void glq_glDepthFunc(GLenum func)
{
   struct a_glDepthFunc *a;
   if (!glq_on)
   {
      glDepthFunc(func);
      return;
   }
   a = (struct a_glDepthFunc*)glq_add(x_glDepthFunc, sizeof(*a));
   a->func = func;
   glq_commit();
}

struct a_glDepthMask {
   GLboolean flag;
};
static void x_glDepthMask(const void *p)
{
   const struct a_glDepthMask *a = (const struct a_glDepthMask*)p;
   (void)a;
   glDepthMask(a->flag);
}
void glq_glDepthMask(GLboolean flag)
{
   struct a_glDepthMask *a;
   if (!glq_on)
   {
      glDepthMask(flag);
      return;
   }
   a = (struct a_glDepthMask*)glq_add(x_glDepthMask, sizeof(*a));
   a->flag = flag;
   glq_commit();
}

struct a_glDepthRangef {
   GLfloat n;
   GLfloat f;
};
static void x_glDepthRangef(const void *p)
{
   const struct a_glDepthRangef *a = (const struct a_glDepthRangef*)p;
   (void)a;
   glDepthRangef(a->n, a->f);
}
void glq_glDepthRangef(GLfloat n, GLfloat f)
{
   struct a_glDepthRangef *a;
   if (!glq_on)
   {
      glDepthRangef(n, f);
      return;
   }
   a = (struct a_glDepthRangef*)glq_add(x_glDepthRangef, sizeof(*a));
   a->n = n;
   a->f = f;
   glq_commit();
}

struct a_glDetachShader {
   GLuint program;
   GLuint shader;
};
static void x_glDetachShader(const void *p)
{
   const struct a_glDetachShader *a = (const struct a_glDetachShader*)p;
   (void)a;
   glDetachShader(a->program, a->shader);
}
void glq_glDetachShader(GLuint program, GLuint shader)
{
   struct a_glDetachShader *a;
   if (!glq_on)
   {
      glDetachShader(program, shader);
      return;
   }
   a = (struct a_glDetachShader*)glq_add(x_glDetachShader, sizeof(*a));
   a->program = program;
   a->shader = shader;
   glq_commit();
}

struct a_glDisable {
   GLenum cap;
};
static void x_glDisable(const void *p)
{
   const struct a_glDisable *a = (const struct a_glDisable*)p;
   (void)a;
   glDisable(a->cap);
}
void glq_glDisable(GLenum cap)
{
   struct a_glDisable *a;
   if (!glq_on)
   {
      glDisable(cap);
      return;
   }
   a = (struct a_glDisable*)glq_add(x_glDisable, sizeof(*a));
   a->cap = cap;
   glq_commit();
}

struct a_glDrawBuffers {
   GLsizei n;
   const GLenum * bufs;
};
static void x_glDrawBuffers(const void *p)
{
   const struct a_glDrawBuffers *a = (const struct a_glDrawBuffers*)p;
   (void)a;
   glDrawBuffers(a->n, (const void*)(a + 1));
}
void glq_glDrawBuffers(GLsizei n, const GLenum * bufs)
{
   struct a_glDrawBuffers *a;
   if (!glq_on)
   {
      glDrawBuffers(n, bufs);
      return;
   }
   {
      const size_t bytes = n * 4;
      a = (struct a_glDrawBuffers*)glq_add(x_glDrawBuffers, sizeof(*a) + bytes);
      memcpy(a + 1, bufs, bytes);
   }
   a->n = n;
   glq_commit();
}

struct a_glEnable {
   GLenum cap;
};
static void x_glEnable(const void *p)
{
   const struct a_glEnable *a = (const struct a_glEnable*)p;
   (void)a;
   glEnable(a->cap);
}
void glq_glEnable(GLenum cap)
{
   struct a_glEnable *a;
   if (!glq_on)
   {
      glEnable(cap);
      return;
   }
   a = (struct a_glEnable*)glq_add(x_glEnable, sizeof(*a));
   a->cap = cap;
   glq_commit();
}

struct a_glEndQuery {
   GLenum target;
};
static void x_glEndQuery(const void *p)
{
   const struct a_glEndQuery *a = (const struct a_glEndQuery*)p;
   (void)a;
   glEndQuery(a->target);
}
void glq_glEndQuery(GLenum target)
{
   struct a_glEndQuery *a;
   if (!glq_on)
   {
      glEndQuery(target);
      return;
   }
   a = (struct a_glEndQuery*)glq_add(x_glEndQuery, sizeof(*a));
   a->target = target;
   glq_commit();
}

struct s_glFenceSync {
   GLenum condition;
   GLbitfield flags;
   GLsync result;
};
static void y_glFenceSync(void *p)
{
   struct s_glFenceSync *a = (struct s_glFenceSync*)p;
   (void)a;
   a->result = glFenceSync(a->condition, a->flags);
}
GLsync glq_glFenceSync(GLenum condition, GLbitfield flags)
{
   struct s_glFenceSync a;
   if (!glq_on)
   {
      return glFenceSync(condition, flags);
   }
   a.condition = condition;
   a.flags = flags;
   glq_call(y_glFenceSync, &a, "glFenceSync");
   return a.result;
}

struct s_glFinish {
   int none;
};
static void y_glFinish(void *p)
{
   struct s_glFinish *a = (struct s_glFinish*)p;
   (void)a;
   glFinish();
}
void glq_glFinish(void)
{
   struct s_glFinish a;
   if (!glq_on)
   {
      glFinish();
      return;
   }
   glq_call(y_glFinish, &a, "glFinish");
}

struct a_glFlush {
   int none;
};
static void x_glFlush(const void *p)
{
   const struct a_glFlush *a = (const struct a_glFlush*)p;
   (void)a;
   glFlush();
}
void glq_glFlush(void)
{
   struct a_glFlush *a;
   if (!glq_on)
   {
      glFlush();
      return;
   }
   a = (struct a_glFlush*)glq_add(x_glFlush, sizeof(*a));
   (void)a;
   glq_commit();
}

struct a_glFlushMappedBufferRange {
   GLenum target;
   GLintptr offset;
   GLsizeiptr length;
};
static void x_glFlushMappedBufferRange(const void *p)
{
   const struct a_glFlushMappedBufferRange *a = (const struct a_glFlushMappedBufferRange*)p;
   (void)a;
   glFlushMappedBufferRange(a->target, a->offset, a->length);
}
void glq_glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length)
{
   struct a_glFlushMappedBufferRange *a;
   if (!glq_on)
   {
      glFlushMappedBufferRange(target, offset, length);
      return;
   }
   a = (struct a_glFlushMappedBufferRange*)glq_add(x_glFlushMappedBufferRange, sizeof(*a));
   a->target = target;
   a->offset = offset;
   a->length = length;
   glq_commit();
}

struct a_glFramebufferRenderbuffer {
   GLenum target;
   GLenum attachment;
   GLenum renderbuffertarget;
   GLuint renderbuffer;
};
static void x_glFramebufferRenderbuffer(const void *p)
{
   const struct a_glFramebufferRenderbuffer *a = (const struct a_glFramebufferRenderbuffer*)p;
   (void)a;
   glFramebufferRenderbuffer(a->target, a->attachment, a->renderbuffertarget, a->renderbuffer);
}
void glq_glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)
{
   struct a_glFramebufferRenderbuffer *a;
   if (!glq_on)
   {
      glFramebufferRenderbuffer(target, attachment, renderbuffertarget, renderbuffer);
      return;
   }
   a = (struct a_glFramebufferRenderbuffer*)glq_add(x_glFramebufferRenderbuffer, sizeof(*a));
   a->target = target;
   a->attachment = attachment;
   a->renderbuffertarget = renderbuffertarget;
   a->renderbuffer = renderbuffer;
   glq_commit();
}

struct a_glFramebufferTexture2D {
   GLenum target;
   GLenum attachment;
   GLenum textarget;
   GLuint texture;
   GLint level;
};
static void x_glFramebufferTexture2D(const void *p)
{
   const struct a_glFramebufferTexture2D *a = (const struct a_glFramebufferTexture2D*)p;
   (void)a;
   glFramebufferTexture2D(a->target, a->attachment, a->textarget, a->texture, a->level);
}
void glq_glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
{
   struct a_glFramebufferTexture2D *a;
   if (!glq_on)
   {
      glFramebufferTexture2D(target, attachment, textarget, texture, level);
      return;
   }
   a = (struct a_glFramebufferTexture2D*)glq_add(x_glFramebufferTexture2D, sizeof(*a));
   a->target = target;
   a->attachment = attachment;
   a->textarget = textarget;
   a->texture = texture;
   a->level = level;
   glq_commit();
}

struct a_glFrontFace {
   GLenum mode;
};
static void x_glFrontFace(const void *p)
{
   const struct a_glFrontFace *a = (const struct a_glFrontFace*)p;
   (void)a;
   glFrontFace(a->mode);
}
void glq_glFrontFace(GLenum mode)
{
   struct a_glFrontFace *a;
   if (!glq_on)
   {
      glFrontFace(mode);
      return;
   }
   a = (struct a_glFrontFace*)glq_add(x_glFrontFace, sizeof(*a));
   a->mode = mode;
   glq_commit();
}

struct s_glGenQueries {
   GLsizei n;
   GLuint * ids;
};
static void y_glGenQueries(void *p)
{
   struct s_glGenQueries *a = (struct s_glGenQueries*)p;
   (void)a;
   glGenQueries(a->n, a->ids);
}
void glq_glGenQueries(GLsizei n, GLuint * ids)
{
   struct s_glGenQueries a;
   if (!glq_on)
   {
      glGenQueries(n, ids);
      return;
   }
   a.n = n;
   a.ids = ids;
   glq_call(y_glGenQueries, &a, "glGenQueries");
}

struct s_glGenSamplers {
   GLsizei count;
   GLuint * samplers;
};
static void y_glGenSamplers(void *p)
{
   struct s_glGenSamplers *a = (struct s_glGenSamplers*)p;
   (void)a;
   glGenSamplers(a->count, a->samplers);
}
void glq_glGenSamplers(GLsizei count, GLuint * samplers)
{
   struct s_glGenSamplers a;
   if (!glq_on)
   {
      glGenSamplers(count, samplers);
      return;
   }
   a.count = count;
   a.samplers = samplers;
   glq_call(y_glGenSamplers, &a, "glGenSamplers");
}

struct a_glGenerateMipmap {
   GLenum target;
};
static void x_glGenerateMipmap(const void *p)
{
   const struct a_glGenerateMipmap *a = (const struct a_glGenerateMipmap*)p;
   (void)a;
   glGenerateMipmap(a->target);
}
void glq_glGenerateMipmap(GLenum target)
{
   struct a_glGenerateMipmap *a;
   if (!glq_on)
   {
      glGenerateMipmap(target);
      return;
   }
   a = (struct a_glGenerateMipmap*)glq_add(x_glGenerateMipmap, sizeof(*a));
   a->target = target;
   glq_commit();
}

struct s_glGetActiveUniform {
   GLuint program;
   GLuint index;
   GLsizei bufSize;
   GLsizei * length;
   GLint * size;
   GLenum * type;
   GLchar * name;
};
static void y_glGetActiveUniform(void *p)
{
   struct s_glGetActiveUniform *a = (struct s_glGetActiveUniform*)p;
   (void)a;
   glGetActiveUniform(a->program, a->index, a->bufSize, a->length, a->size, a->type, a->name);
}
void glq_glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLint * size, GLenum * type, GLchar * name)
{
   struct s_glGetActiveUniform a;
   if (!glq_on)
   {
      glGetActiveUniform(program, index, bufSize, length, size, type, name);
      return;
   }
   a.program = program;
   a.index = index;
   a.bufSize = bufSize;
   a.length = length;
   a.size = size;
   a.type = type;
   a.name = name;
   glq_call(y_glGetActiveUniform, &a, "glGetActiveUniform");
}

struct s_glGetActiveUniformBlockiv {
   GLuint program;
   GLuint uniformBlockIndex;
   GLenum pname;
   GLint * params;
};
static void y_glGetActiveUniformBlockiv(void *p)
{
   struct s_glGetActiveUniformBlockiv *a = (struct s_glGetActiveUniformBlockiv*)p;
   (void)a;
   glGetActiveUniformBlockiv(a->program, a->uniformBlockIndex, a->pname, a->params);
}
void glq_glGetActiveUniformBlockiv(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint * params)
{
   struct s_glGetActiveUniformBlockiv a;
   if (!glq_on)
   {
      glGetActiveUniformBlockiv(program, uniformBlockIndex, pname, params);
      return;
   }
   a.program = program;
   a.uniformBlockIndex = uniformBlockIndex;
   a.pname = pname;
   a.params = params;
   glq_call(y_glGetActiveUniformBlockiv, &a, "glGetActiveUniformBlockiv");
}

struct s_glGetActiveUniformsiv {
   GLuint program;
   GLsizei uniformCount;
   const GLuint * uniformIndices;
   GLenum pname;
   GLint * params;
};
static void y_glGetActiveUniformsiv(void *p)
{
   struct s_glGetActiveUniformsiv *a = (struct s_glGetActiveUniformsiv*)p;
   (void)a;
   glGetActiveUniformsiv(a->program, a->uniformCount, a->uniformIndices, a->pname, a->params);
}
void glq_glGetActiveUniformsiv(GLuint program, GLsizei uniformCount, const GLuint * uniformIndices, GLenum pname, GLint * params)
{
   struct s_glGetActiveUniformsiv a;
   if (!glq_on)
   {
      glGetActiveUniformsiv(program, uniformCount, uniformIndices, pname, params);
      return;
   }
   a.program = program;
   a.uniformCount = uniformCount;
   a.uniformIndices = uniformIndices;
   a.pname = pname;
   a.params = params;
   glq_call(y_glGetActiveUniformsiv, &a, "glGetActiveUniformsiv");
}

struct s_glGetAttribLocation {
   GLuint program;
   const GLchar * name;
   GLint result;
};
static void y_glGetAttribLocation(void *p)
{
   struct s_glGetAttribLocation *a = (struct s_glGetAttribLocation*)p;
   (void)a;
   a->result = glGetAttribLocation(a->program, a->name);
}
GLint glq_glGetAttribLocation(GLuint program, const GLchar * name)
{
   struct s_glGetAttribLocation a;
   if (!glq_on)
   {
      return glGetAttribLocation(program, name);
   }
   a.program = program;
   a.name = name;
   glq_call(y_glGetAttribLocation, &a, "glGetAttribLocation");
   return a.result;
}

struct s_glGetFloatv {
   GLenum pname;
   GLfloat * data;
};
static void y_glGetFloatv(void *p)
{
   struct s_glGetFloatv *a = (struct s_glGetFloatv*)p;
   (void)a;
   glGetFloatv(a->pname, a->data);
}
void glq_glGetFloatv(GLenum pname, GLfloat * data)
{
   struct s_glGetFloatv a;
   if (!glq_on)
   {
      glGetFloatv(pname, data);
      return;
   }
   a.pname = pname;
   a.data = data;
   glq_call(y_glGetFloatv, &a, "glGetFloatv");
}

struct s_glGetFramebufferAttachmentParameteriv {
   GLenum target;
   GLenum attachment;
   GLenum pname;
   GLint * params;
};
static void y_glGetFramebufferAttachmentParameteriv(void *p)
{
   struct s_glGetFramebufferAttachmentParameteriv *a = (struct s_glGetFramebufferAttachmentParameteriv*)p;
   (void)a;
   glGetFramebufferAttachmentParameteriv(a->target, a->attachment, a->pname, a->params);
}
void glq_glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint * params)
{
   struct s_glGetFramebufferAttachmentParameteriv a;
   if (!glq_on)
   {
      glGetFramebufferAttachmentParameteriv(target, attachment, pname, params);
      return;
   }
   a.target = target;
   a.attachment = attachment;
   a.pname = pname;
   a.params = params;
   glq_call(y_glGetFramebufferAttachmentParameteriv, &a, "glGetFramebufferAttachmentParameteriv");
}

struct s_glGetInteger64v {
   GLenum pname;
   GLint64 * data;
};
static void y_glGetInteger64v(void *p)
{
   struct s_glGetInteger64v *a = (struct s_glGetInteger64v*)p;
   (void)a;
   glGetInteger64v(a->pname, a->data);
}
void glq_glGetInteger64v(GLenum pname, GLint64 * data)
{
   struct s_glGetInteger64v a;
   if (!glq_on)
   {
      glGetInteger64v(pname, data);
      return;
   }
   a.pname = pname;
   a.data = data;
   glq_call(y_glGetInteger64v, &a, "glGetInteger64v");
}

struct s_glGetIntegerv {
   GLenum pname;
   GLint * data;
};
static void y_glGetIntegerv(void *p)
{
   struct s_glGetIntegerv *a = (struct s_glGetIntegerv*)p;
   (void)a;
   glGetIntegerv(a->pname, a->data);
}
void glq_glGetIntegerv(GLenum pname, GLint * data)
{
   struct s_glGetIntegerv a;
   if (!glq_on)
   {
      glGetIntegerv(pname, data);
      return;
   }
   a.pname = pname;
   a.data = data;
   glq_call(y_glGetIntegerv, &a, "glGetIntegerv");
}

struct s_glGetProgramBinary {
   GLuint program;
   GLsizei bufSize;
   GLsizei * length;
   GLenum * binaryFormat;
   void * binary;
};
static void y_glGetProgramBinary(void *p)
{
   struct s_glGetProgramBinary *a = (struct s_glGetProgramBinary*)p;
   (void)a;
   glGetProgramBinary(a->program, a->bufSize, a->length, a->binaryFormat, a->binary);
}
void glq_glGetProgramBinary(GLuint program, GLsizei bufSize, GLsizei * length, GLenum * binaryFormat, void * binary)
{
   struct s_glGetProgramBinary a;
   if (!glq_on)
   {
      glGetProgramBinary(program, bufSize, length, binaryFormat, binary);
      return;
   }
   a.program = program;
   a.bufSize = bufSize;
   a.length = length;
   a.binaryFormat = binaryFormat;
   a.binary = binary;
   glq_call(y_glGetProgramBinary, &a, "glGetProgramBinary");
}

struct s_glGetProgramInfoLog {
   GLuint program;
   GLsizei bufSize;
   GLsizei * length;
   GLchar * infoLog;
};
static void y_glGetProgramInfoLog(void *p)
{
   struct s_glGetProgramInfoLog *a = (struct s_glGetProgramInfoLog*)p;
   (void)a;
   glGetProgramInfoLog(a->program, a->bufSize, a->length, a->infoLog);
}
void glq_glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei * length, GLchar * infoLog)
{
   struct s_glGetProgramInfoLog a;
   if (!glq_on)
   {
      glGetProgramInfoLog(program, bufSize, length, infoLog);
      return;
   }
   a.program = program;
   a.bufSize = bufSize;
   a.length = length;
   a.infoLog = infoLog;
   glq_call(y_glGetProgramInfoLog, &a, "glGetProgramInfoLog");
}

struct s_glGetProgramiv {
   GLuint program;
   GLenum pname;
   GLint * params;
};
static void y_glGetProgramiv(void *p)
{
   struct s_glGetProgramiv *a = (struct s_glGetProgramiv*)p;
   (void)a;
   glGetProgramiv(a->program, a->pname, a->params);
}
void glq_glGetProgramiv(GLuint program, GLenum pname, GLint * params)
{
   struct s_glGetProgramiv a;
   if (!glq_on)
   {
      glGetProgramiv(program, pname, params);
      return;
   }
   a.program = program;
   a.pname = pname;
   a.params = params;
   glq_call(y_glGetProgramiv, &a, "glGetProgramiv");
}

struct s_glGetQueryObjectuiv {
   GLuint id;
   GLenum pname;
   GLuint * params;
};
static void y_glGetQueryObjectuiv(void *p)
{
   struct s_glGetQueryObjectuiv *a = (struct s_glGetQueryObjectuiv*)p;
   (void)a;
   glGetQueryObjectuiv(a->id, a->pname, a->params);
}
void glq_glGetQueryObjectuiv(GLuint id, GLenum pname, GLuint * params)
{
   struct s_glGetQueryObjectuiv a;
   if (!glq_on)
   {
      glGetQueryObjectuiv(id, pname, params);
      return;
   }
   a.id = id;
   a.pname = pname;
   a.params = params;
   glq_call(y_glGetQueryObjectuiv, &a, "glGetQueryObjectuiv");
}

struct s_glGetShaderInfoLog {
   GLuint shader;
   GLsizei bufSize;
   GLsizei * length;
   GLchar * infoLog;
};
static void y_glGetShaderInfoLog(void *p)
{
   struct s_glGetShaderInfoLog *a = (struct s_glGetShaderInfoLog*)p;
   (void)a;
   glGetShaderInfoLog(a->shader, a->bufSize, a->length, a->infoLog);
}
void glq_glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei * length, GLchar * infoLog)
{
   struct s_glGetShaderInfoLog a;
   if (!glq_on)
   {
      glGetShaderInfoLog(shader, bufSize, length, infoLog);
      return;
   }
   a.shader = shader;
   a.bufSize = bufSize;
   a.length = length;
   a.infoLog = infoLog;
   glq_call(y_glGetShaderInfoLog, &a, "glGetShaderInfoLog");
}

struct s_glGetShaderiv {
   GLuint shader;
   GLenum pname;
   GLint * params;
};
static void y_glGetShaderiv(void *p)
{
   struct s_glGetShaderiv *a = (struct s_glGetShaderiv*)p;
   (void)a;
   glGetShaderiv(a->shader, a->pname, a->params);
}
void glq_glGetShaderiv(GLuint shader, GLenum pname, GLint * params)
{
   struct s_glGetShaderiv a;
   if (!glq_on)
   {
      glGetShaderiv(shader, pname, params);
      return;
   }
   a.shader = shader;
   a.pname = pname;
   a.params = params;
   glq_call(y_glGetShaderiv, &a, "glGetShaderiv");
}

struct s_glGetString {
   GLenum name;
   const GLubyte * result;
};
static void y_glGetString(void *p)
{
   struct s_glGetString *a = (struct s_glGetString*)p;
   (void)a;
   a->result = glGetString(a->name);
}
const GLubyte * glq_glGetString(GLenum name)
{
   struct s_glGetString a;
   if (!glq_on)
   {
      return glGetString(name);
   }
   a.name = name;
   glq_call(y_glGetString, &a, "glGetString");
   return a.result;
}

struct s_glGetStringi {
   GLenum name;
   GLuint index;
   const GLubyte * result;
};
static void y_glGetStringi(void *p)
{
   struct s_glGetStringi *a = (struct s_glGetStringi*)p;
   (void)a;
   a->result = glGetStringi(a->name, a->index);
}
const GLubyte * glq_glGetStringi(GLenum name, GLuint index)
{
   struct s_glGetStringi a;
   if (!glq_on)
   {
      return glGetStringi(name, index);
   }
   a.name = name;
   a.index = index;
   glq_call(y_glGetStringi, &a, "glGetStringi");
   return a.result;
}

struct s_glGetUniformBlockIndex {
   GLuint program;
   const GLchar * uniformBlockName;
   GLuint result;
};
static void y_glGetUniformBlockIndex(void *p)
{
   struct s_glGetUniformBlockIndex *a = (struct s_glGetUniformBlockIndex*)p;
   (void)a;
   a->result = glGetUniformBlockIndex(a->program, a->uniformBlockName);
}
GLuint glq_glGetUniformBlockIndex(GLuint program, const GLchar * uniformBlockName)
{
   struct s_glGetUniformBlockIndex a;
   if (!glq_on)
   {
      return glGetUniformBlockIndex(program, uniformBlockName);
   }
   a.program = program;
   a.uniformBlockName = uniformBlockName;
   glq_call(y_glGetUniformBlockIndex, &a, "glGetUniformBlockIndex");
   return a.result;
}

struct s_glGetUniformIndices {
   GLuint program;
   GLsizei uniformCount;
   const GLchar *const* uniformNames;
   GLuint * uniformIndices;
};
static void y_glGetUniformIndices(void *p)
{
   struct s_glGetUniformIndices *a = (struct s_glGetUniformIndices*)p;
   (void)a;
   glGetUniformIndices(a->program, a->uniformCount, a->uniformNames, a->uniformIndices);
}
void glq_glGetUniformIndices(GLuint program, GLsizei uniformCount, const GLchar *const* uniformNames, GLuint * uniformIndices)
{
   struct s_glGetUniformIndices a;
   if (!glq_on)
   {
      glGetUniformIndices(program, uniformCount, uniformNames, uniformIndices);
      return;
   }
   a.program = program;
   a.uniformCount = uniformCount;
   a.uniformNames = uniformNames;
   a.uniformIndices = uniformIndices;
   glq_call(y_glGetUniformIndices, &a, "glGetUniformIndices");
}

struct s_glGetUniformLocation {
   GLuint program;
   const GLchar * name;
   GLint result;
};
static void y_glGetUniformLocation(void *p)
{
   struct s_glGetUniformLocation *a = (struct s_glGetUniformLocation*)p;
   (void)a;
   a->result = glGetUniformLocation(a->program, a->name);
}
GLint glq_glGetUniformLocation(GLuint program, const GLchar * name)
{
   struct s_glGetUniformLocation a;
   if (!glq_on)
   {
      return glGetUniformLocation(program, name);
   }
   a.program = program;
   a.name = name;
   glq_call(y_glGetUniformLocation, &a, "glGetUniformLocation");
   return a.result;
}

struct a_glInvalidateFramebuffer {
   GLenum target;
   GLsizei numAttachments;
   const GLenum * attachments;
};
static void x_glInvalidateFramebuffer(const void *p)
{
   const struct a_glInvalidateFramebuffer *a = (const struct a_glInvalidateFramebuffer*)p;
   (void)a;
   glInvalidateFramebuffer(a->target, a->numAttachments, (const void*)(a + 1));
}
void glq_glInvalidateFramebuffer(GLenum target, GLsizei numAttachments, const GLenum * attachments)
{
   struct a_glInvalidateFramebuffer *a;
   if (!glq_on)
   {
      glInvalidateFramebuffer(target, numAttachments, attachments);
      return;
   }
   {
      const size_t bytes = numAttachments * 4;
      a = (struct a_glInvalidateFramebuffer*)glq_add(x_glInvalidateFramebuffer, sizeof(*a) + bytes);
      memcpy(a + 1, attachments, bytes);
   }
   a->target = target;
   a->numAttachments = numAttachments;
   glq_commit();
}

struct s_glIsProgram {
   GLuint program;
   GLboolean result;
};
static void y_glIsProgram(void *p)
{
   struct s_glIsProgram *a = (struct s_glIsProgram*)p;
   (void)a;
   a->result = glIsProgram(a->program);
}
GLboolean glq_glIsProgram(GLuint program)
{
   struct s_glIsProgram a;
   if (!glq_on)
   {
      return glIsProgram(program);
   }
   a.program = program;
   glq_call(y_glIsProgram, &a, "glIsProgram");
   return a.result;
}

struct a_glLineWidth {
   GLfloat width;
};
static void x_glLineWidth(const void *p)
{
   const struct a_glLineWidth *a = (const struct a_glLineWidth*)p;
   (void)a;
   glLineWidth(a->width);
}
void glq_glLineWidth(GLfloat width)
{
   struct a_glLineWidth *a;
   if (!glq_on)
   {
      glLineWidth(width);
      return;
   }
   a = (struct a_glLineWidth*)glq_add(x_glLineWidth, sizeof(*a));
   a->width = width;
   glq_commit();
}

struct a_glLinkProgram {
   GLuint program;
};
static void x_glLinkProgram(const void *p)
{
   const struct a_glLinkProgram *a = (const struct a_glLinkProgram*)p;
   (void)a;
   glLinkProgram(a->program);
}
void glq_glLinkProgram(GLuint program)
{
   struct a_glLinkProgram *a;
   if (!glq_on)
   {
      glLinkProgram(program);
      return;
   }
   a = (struct a_glLinkProgram*)glq_add(x_glLinkProgram, sizeof(*a));
   a->program = program;
   glq_commit();
}

struct s_glMapBufferRange {
   GLenum target;
   GLintptr offset;
   GLsizeiptr length;
   GLbitfield access;
   void * result;
};
static void y_glMapBufferRange(void *p)
{
   struct s_glMapBufferRange *a = (struct s_glMapBufferRange*)p;
   (void)a;
   a->result = glMapBufferRange(a->target, a->offset, a->length, a->access);
}
void * glq_glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access)
{
   struct s_glMapBufferRange a;
   if (!glq_on)
   {
      return glMapBufferRange(target, offset, length, access);
   }
   a.target = target;
   a.offset = offset;
   a.length = length;
   a.access = access;
   glq_call(y_glMapBufferRange, &a, "glMapBufferRange");
   return a.result;
}

struct a_glMemoryBarrier {
   GLbitfield barriers;
};
static void x_glMemoryBarrier(const void *p)
{
   const struct a_glMemoryBarrier *a = (const struct a_glMemoryBarrier*)p;
   (void)a;
   glMemoryBarrier(a->barriers);
}
void glq_glMemoryBarrier(GLbitfield barriers)
{
   struct a_glMemoryBarrier *a;
   if (!glq_on)
   {
      glMemoryBarrier(barriers);
      return;
   }
   a = (struct a_glMemoryBarrier*)glq_add(x_glMemoryBarrier, sizeof(*a));
   a->barriers = barriers;
   glq_commit();
}

struct a_glPolygonOffset {
   GLfloat factor;
   GLfloat units;
};
static void x_glPolygonOffset(const void *p)
{
   const struct a_glPolygonOffset *a = (const struct a_glPolygonOffset*)p;
   (void)a;
   glPolygonOffset(a->factor, a->units);
}
void glq_glPolygonOffset(GLfloat factor, GLfloat units)
{
   struct a_glPolygonOffset *a;
   if (!glq_on)
   {
      glPolygonOffset(factor, units);
      return;
   }
   a = (struct a_glPolygonOffset*)glq_add(x_glPolygonOffset, sizeof(*a));
   a->factor = factor;
   a->units = units;
   glq_commit();
}

struct s_glProgramBinary {
   GLuint program;
   GLenum binaryFormat;
   const void * binary;
   GLsizei length;
};
static void y_glProgramBinary(void *p)
{
   struct s_glProgramBinary *a = (struct s_glProgramBinary*)p;
   (void)a;
   glProgramBinary(a->program, a->binaryFormat, a->binary, a->length);
}
void glq_glProgramBinary(GLuint program, GLenum binaryFormat, const void * binary, GLsizei length)
{
   struct s_glProgramBinary a;
   if (!glq_on)
   {
      glProgramBinary(program, binaryFormat, binary, length);
      return;
   }
   a.program = program;
   a.binaryFormat = binaryFormat;
   a.binary = binary;
   a.length = length;
   glq_call(y_glProgramBinary, &a, "glProgramBinary");
}

struct a_glProgramParameteri {
   GLuint program;
   GLenum pname;
   GLint value;
};
static void x_glProgramParameteri(const void *p)
{
   const struct a_glProgramParameteri *a = (const struct a_glProgramParameteri*)p;
   (void)a;
   glProgramParameteri(a->program, a->pname, a->value);
}
void glq_glProgramParameteri(GLuint program, GLenum pname, GLint value)
{
   struct a_glProgramParameteri *a;
   if (!glq_on)
   {
      glProgramParameteri(program, pname, value);
      return;
   }
   a = (struct a_glProgramParameteri*)glq_add(x_glProgramParameteri, sizeof(*a));
   a->program = program;
   a->pname = pname;
   a->value = value;
   glq_commit();
}

struct a_glReadBuffer {
   GLenum src;
};
static void x_glReadBuffer(const void *p)
{
   const struct a_glReadBuffer *a = (const struct a_glReadBuffer*)p;
   (void)a;
   glReadBuffer(a->src);
}
void glq_glReadBuffer(GLenum src)
{
   struct a_glReadBuffer *a;
   if (!glq_on)
   {
      glReadBuffer(src);
      return;
   }
   a = (struct a_glReadBuffer*)glq_add(x_glReadBuffer, sizeof(*a));
   a->src = src;
   glq_commit();
}

struct a_glRenderbufferStorage {
   GLenum target;
   GLenum internalformat;
   GLsizei width;
   GLsizei height;
};
static void x_glRenderbufferStorage(const void *p)
{
   const struct a_glRenderbufferStorage *a = (const struct a_glRenderbufferStorage*)p;
   (void)a;
   glRenderbufferStorage(a->target, a->internalformat, a->width, a->height);
}
void glq_glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height)
{
   struct a_glRenderbufferStorage *a;
   if (!glq_on)
   {
      glRenderbufferStorage(target, internalformat, width, height);
      return;
   }
   a = (struct a_glRenderbufferStorage*)glq_add(x_glRenderbufferStorage, sizeof(*a));
   a->target = target;
   a->internalformat = internalformat;
   a->width = width;
   a->height = height;
   glq_commit();
}

struct a_glRenderbufferStorageMultisample {
   GLenum target;
   GLsizei samples;
   GLenum internalformat;
   GLsizei width;
   GLsizei height;
};
static void x_glRenderbufferStorageMultisample(const void *p)
{
   const struct a_glRenderbufferStorageMultisample *a = (const struct a_glRenderbufferStorageMultisample*)p;
   (void)a;
   glRenderbufferStorageMultisample(a->target, a->samples, a->internalformat, a->width, a->height);
}
void glq_glRenderbufferStorageMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)
{
   struct a_glRenderbufferStorageMultisample *a;
   if (!glq_on)
   {
      glRenderbufferStorageMultisample(target, samples, internalformat, width, height);
      return;
   }
   a = (struct a_glRenderbufferStorageMultisample*)glq_add(x_glRenderbufferStorageMultisample, sizeof(*a));
   a->target = target;
   a->samples = samples;
   a->internalformat = internalformat;
   a->width = width;
   a->height = height;
   glq_commit();
}

struct a_glSamplerParameteri {
   GLuint sampler;
   GLenum pname;
   GLint param;
};
static void x_glSamplerParameteri(const void *p)
{
   const struct a_glSamplerParameteri *a = (const struct a_glSamplerParameteri*)p;
   (void)a;
   glSamplerParameteri(a->sampler, a->pname, a->param);
}
void glq_glSamplerParameteri(GLuint sampler, GLenum pname, GLint param)
{
   struct a_glSamplerParameteri *a;
   if (!glq_on)
   {
      glSamplerParameteri(sampler, pname, param);
      return;
   }
   a = (struct a_glSamplerParameteri*)glq_add(x_glSamplerParameteri, sizeof(*a));
   a->sampler = sampler;
   a->pname = pname;
   a->param = param;
   glq_commit();
}

struct a_glScissor {
   GLint x;
   GLint y;
   GLsizei width;
   GLsizei height;
};
static void x_glScissor(const void *p)
{
   const struct a_glScissor *a = (const struct a_glScissor*)p;
   (void)a;
   glScissor(a->x, a->y, a->width, a->height);
}
void glq_glScissor(GLint x, GLint y, GLsizei width, GLsizei height)
{
   struct a_glScissor *a;
   if (!glq_on)
   {
      glScissor(x, y, width, height);
      return;
   }
   a = (struct a_glScissor*)glq_add(x_glScissor, sizeof(*a));
   a->x = x;
   a->y = y;
   a->width = width;
   a->height = height;
   glq_commit();
}

struct s_glShaderSource {
   GLuint shader;
   GLsizei count;
   const GLchar *const* string;
   const GLint * length;
};
static void y_glShaderSource(void *p)
{
   struct s_glShaderSource *a = (struct s_glShaderSource*)p;
   (void)a;
   glShaderSource(a->shader, a->count, a->string, a->length);
}
void glq_glShaderSource(GLuint shader, GLsizei count, const GLchar *const* string, const GLint * length)
{
   struct s_glShaderSource a;
   if (!glq_on)
   {
      glShaderSource(shader, count, string, length);
      return;
   }
   a.shader = shader;
   a.count = count;
   a.string = string;
   a.length = length;
   glq_call(y_glShaderSource, &a, "glShaderSource");
}

struct a_glStencilFunc {
   GLenum func;
   GLint ref;
   GLuint mask;
};
static void x_glStencilFunc(const void *p)
{
   const struct a_glStencilFunc *a = (const struct a_glStencilFunc*)p;
   (void)a;
   glStencilFunc(a->func, a->ref, a->mask);
}
void glq_glStencilFunc(GLenum func, GLint ref, GLuint mask)
{
   struct a_glStencilFunc *a;
   if (!glq_on)
   {
      glStencilFunc(func, ref, mask);
      return;
   }
   a = (struct a_glStencilFunc*)glq_add(x_glStencilFunc, sizeof(*a));
   a->func = func;
   a->ref = ref;
   a->mask = mask;
   glq_commit();
}

struct a_glStencilMask {
   GLuint mask;
};
static void x_glStencilMask(const void *p)
{
   const struct a_glStencilMask *a = (const struct a_glStencilMask*)p;
   (void)a;
   glStencilMask(a->mask);
}
void glq_glStencilMask(GLuint mask)
{
   struct a_glStencilMask *a;
   if (!glq_on)
   {
      glStencilMask(mask);
      return;
   }
   a = (struct a_glStencilMask*)glq_add(x_glStencilMask, sizeof(*a));
   a->mask = mask;
   glq_commit();
}

struct a_glStencilOp {
   GLenum fail;
   GLenum zfail;
   GLenum zpass;
};
static void x_glStencilOp(const void *p)
{
   const struct a_glStencilOp *a = (const struct a_glStencilOp*)p;
   (void)a;
   glStencilOp(a->fail, a->zfail, a->zpass);
}
void glq_glStencilOp(GLenum fail, GLenum zfail, GLenum zpass)
{
   struct a_glStencilOp *a;
   if (!glq_on)
   {
      glStencilOp(fail, zfail, zpass);
      return;
   }
   a = (struct a_glStencilOp*)glq_add(x_glStencilOp, sizeof(*a));
   a->fail = fail;
   a->zfail = zfail;
   a->zpass = zpass;
   glq_commit();
}

struct s_glTexImage3D {
   GLenum target;
   GLint level;
   GLint internalformat;
   GLsizei width;
   GLsizei height;
   GLsizei depth;
   GLint border;
   GLenum format;
   GLenum type;
   const void * pixels;
};
static void y_glTexImage3D(void *p)
{
   struct s_glTexImage3D *a = (struct s_glTexImage3D*)p;
   (void)a;
   glTexImage3D(a->target, a->level, a->internalformat, a->width, a->height, a->depth, a->border, a->format, a->type, a->pixels);
}
void glq_glTexImage3D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void * pixels)
{
   struct s_glTexImage3D a;
   if (!glq_on)
   {
      glTexImage3D(target, level, internalformat, width, height, depth, border, format, type, pixels);
      return;
   }
   a.target = target;
   a.level = level;
   a.internalformat = internalformat;
   a.width = width;
   a.height = height;
   a.depth = depth;
   a.border = border;
   a.format = format;
   a.type = type;
   a.pixels = pixels;
   glq_call(y_glTexImage3D, &a, "glTexImage3D");
}

struct a_glTexParameterf {
   GLenum target;
   GLenum pname;
   GLfloat param;
};
static void x_glTexParameterf(const void *p)
{
   const struct a_glTexParameterf *a = (const struct a_glTexParameterf*)p;
   (void)a;
   glTexParameterf(a->target, a->pname, a->param);
}
void glq_glTexParameterf(GLenum target, GLenum pname, GLfloat param)
{
   struct a_glTexParameterf *a;
   if (!glq_on)
   {
      glTexParameterf(target, pname, param);
      return;
   }
   a = (struct a_glTexParameterf*)glq_add(x_glTexParameterf, sizeof(*a));
   a->target = target;
   a->pname = pname;
   a->param = param;
   glq_commit();
}

struct a_glTexParameteri {
   GLenum target;
   GLenum pname;
   GLint param;
};
static void x_glTexParameteri(const void *p)
{
   const struct a_glTexParameteri *a = (const struct a_glTexParameteri*)p;
   (void)a;
   glTexParameteri(a->target, a->pname, a->param);
}
void glq_glTexParameteri(GLenum target, GLenum pname, GLint param)
{
   struct a_glTexParameteri *a;
   if (!glq_on)
   {
      glTexParameteri(target, pname, param);
      return;
   }
   a = (struct a_glTexParameteri*)glq_add(x_glTexParameteri, sizeof(*a));
   a->target = target;
   a->pname = pname;
   a->param = param;
   glq_commit();
}

struct a_glTexStorage2D {
   GLenum target;
   GLsizei levels;
   GLenum internalformat;
   GLsizei width;
   GLsizei height;
};
static void x_glTexStorage2D(const void *p)
{
   const struct a_glTexStorage2D *a = (const struct a_glTexStorage2D*)p;
   (void)a;
   glTexStorage2D(a->target, a->levels, a->internalformat, a->width, a->height);
}
void glq_glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
{
   struct a_glTexStorage2D *a;
   if (!glq_on)
   {
      glTexStorage2D(target, levels, internalformat, width, height);
      return;
   }
   a = (struct a_glTexStorage2D*)glq_add(x_glTexStorage2D, sizeof(*a));
   a->target = target;
   a->levels = levels;
   a->internalformat = internalformat;
   a->width = width;
   a->height = height;
   glq_commit();
}

struct a_glUniform1f {
   GLint location;
   GLfloat v0;
};
static void x_glUniform1f(const void *p)
{
   const struct a_glUniform1f *a = (const struct a_glUniform1f*)p;
   (void)a;
   glUniform1f(a->location, a->v0);
}
void glq_glUniform1f(GLint location, GLfloat v0)
{
   struct a_glUniform1f *a;
   if (!glq_on)
   {
      glUniform1f(location, v0);
      return;
   }
   a = (struct a_glUniform1f*)glq_add(x_glUniform1f, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   glq_commit();
}

struct a_glUniform1fv {
   GLint location;
   GLsizei count;
   const GLfloat * value;
};
static void x_glUniform1fv(const void *p)
{
   const struct a_glUniform1fv *a = (const struct a_glUniform1fv*)p;
   (void)a;
   glUniform1fv(a->location, a->count, (const void*)(a + 1));
}
void glq_glUniform1fv(GLint location, GLsizei count, const GLfloat * value)
{
   struct a_glUniform1fv *a;
   if (!glq_on)
   {
      glUniform1fv(location, count, value);
      return;
   }
   {
      const size_t bytes = count * 4;
      a = (struct a_glUniform1fv*)glq_add(x_glUniform1fv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   glq_commit();
}

struct a_glUniform1i {
   GLint location;
   GLint v0;
};
static void x_glUniform1i(const void *p)
{
   const struct a_glUniform1i *a = (const struct a_glUniform1i*)p;
   (void)a;
   glUniform1i(a->location, a->v0);
}
void glq_glUniform1i(GLint location, GLint v0)
{
   struct a_glUniform1i *a;
   if (!glq_on)
   {
      glUniform1i(location, v0);
      return;
   }
   a = (struct a_glUniform1i*)glq_add(x_glUniform1i, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   glq_commit();
}

struct a_glUniform1iv {
   GLint location;
   GLsizei count;
   const GLint * value;
};
static void x_glUniform1iv(const void *p)
{
   const struct a_glUniform1iv *a = (const struct a_glUniform1iv*)p;
   (void)a;
   glUniform1iv(a->location, a->count, (const void*)(a + 1));
}
void glq_glUniform1iv(GLint location, GLsizei count, const GLint * value)
{
   struct a_glUniform1iv *a;
   if (!glq_on)
   {
      glUniform1iv(location, count, value);
      return;
   }
   {
      const size_t bytes = count * 4;
      a = (struct a_glUniform1iv*)glq_add(x_glUniform1iv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   glq_commit();
}

struct a_glUniform1ui {
   GLint location;
   GLuint v0;
};
static void x_glUniform1ui(const void *p)
{
   const struct a_glUniform1ui *a = (const struct a_glUniform1ui*)p;
   (void)a;
   glUniform1ui(a->location, a->v0);
}
void glq_glUniform1ui(GLint location, GLuint v0)
{
   struct a_glUniform1ui *a;
   if (!glq_on)
   {
      glUniform1ui(location, v0);
      return;
   }
   a = (struct a_glUniform1ui*)glq_add(x_glUniform1ui, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   glq_commit();
}

struct a_glUniform2f {
   GLint location;
   GLfloat v0;
   GLfloat v1;
};
static void x_glUniform2f(const void *p)
{
   const struct a_glUniform2f *a = (const struct a_glUniform2f*)p;
   (void)a;
   glUniform2f(a->location, a->v0, a->v1);
}
void glq_glUniform2f(GLint location, GLfloat v0, GLfloat v1)
{
   struct a_glUniform2f *a;
   if (!glq_on)
   {
      glUniform2f(location, v0, v1);
      return;
   }
   a = (struct a_glUniform2f*)glq_add(x_glUniform2f, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   glq_commit();
}

struct a_glUniform2fv {
   GLint location;
   GLsizei count;
   const GLfloat * value;
};
static void x_glUniform2fv(const void *p)
{
   const struct a_glUniform2fv *a = (const struct a_glUniform2fv*)p;
   (void)a;
   glUniform2fv(a->location, a->count, (const void*)(a + 1));
}
void glq_glUniform2fv(GLint location, GLsizei count, const GLfloat * value)
{
   struct a_glUniform2fv *a;
   if (!glq_on)
   {
      glUniform2fv(location, count, value);
      return;
   }
   {
      const size_t bytes = count * 8;
      a = (struct a_glUniform2fv*)glq_add(x_glUniform2fv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   glq_commit();
}

struct a_glUniform2i {
   GLint location;
   GLint v0;
   GLint v1;
};
static void x_glUniform2i(const void *p)
{
   const struct a_glUniform2i *a = (const struct a_glUniform2i*)p;
   (void)a;
   glUniform2i(a->location, a->v0, a->v1);
}
void glq_glUniform2i(GLint location, GLint v0, GLint v1)
{
   struct a_glUniform2i *a;
   if (!glq_on)
   {
      glUniform2i(location, v0, v1);
      return;
   }
   a = (struct a_glUniform2i*)glq_add(x_glUniform2i, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   glq_commit();
}

struct a_glUniform2iv {
   GLint location;
   GLsizei count;
   const GLint * value;
};
static void x_glUniform2iv(const void *p)
{
   const struct a_glUniform2iv *a = (const struct a_glUniform2iv*)p;
   (void)a;
   glUniform2iv(a->location, a->count, (const void*)(a + 1));
}
void glq_glUniform2iv(GLint location, GLsizei count, const GLint * value)
{
   struct a_glUniform2iv *a;
   if (!glq_on)
   {
      glUniform2iv(location, count, value);
      return;
   }
   {
      const size_t bytes = count * 8;
      a = (struct a_glUniform2iv*)glq_add(x_glUniform2iv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   glq_commit();
}

struct a_glUniform2ui {
   GLint location;
   GLuint v0;
   GLuint v1;
};
static void x_glUniform2ui(const void *p)
{
   const struct a_glUniform2ui *a = (const struct a_glUniform2ui*)p;
   (void)a;
   glUniform2ui(a->location, a->v0, a->v1);
}
void glq_glUniform2ui(GLint location, GLuint v0, GLuint v1)
{
   struct a_glUniform2ui *a;
   if (!glq_on)
   {
      glUniform2ui(location, v0, v1);
      return;
   }
   a = (struct a_glUniform2ui*)glq_add(x_glUniform2ui, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   glq_commit();
}

struct a_glUniform2uiv {
   GLint location;
   GLsizei count;
   const GLuint * value;
};
static void x_glUniform2uiv(const void *p)
{
   const struct a_glUniform2uiv *a = (const struct a_glUniform2uiv*)p;
   (void)a;
   glUniform2uiv(a->location, a->count, (const void*)(a + 1));
}
void glq_glUniform2uiv(GLint location, GLsizei count, const GLuint * value)
{
   struct a_glUniform2uiv *a;
   if (!glq_on)
   {
      glUniform2uiv(location, count, value);
      return;
   }
   {
      const size_t bytes = count * 8;
      a = (struct a_glUniform2uiv*)glq_add(x_glUniform2uiv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   glq_commit();
}

struct a_glUniform3f {
   GLint location;
   GLfloat v0;
   GLfloat v1;
   GLfloat v2;
};
static void x_glUniform3f(const void *p)
{
   const struct a_glUniform3f *a = (const struct a_glUniform3f*)p;
   (void)a;
   glUniform3f(a->location, a->v0, a->v1, a->v2);
}
void glq_glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
{
   struct a_glUniform3f *a;
   if (!glq_on)
   {
      glUniform3f(location, v0, v1, v2);
      return;
   }
   a = (struct a_glUniform3f*)glq_add(x_glUniform3f, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   a->v2 = v2;
   glq_commit();
}

struct a_glUniform3fv {
   GLint location;
   GLsizei count;
   const GLfloat * value;
};
static void x_glUniform3fv(const void *p)
{
   const struct a_glUniform3fv *a = (const struct a_glUniform3fv*)p;
   (void)a;
   glUniform3fv(a->location, a->count, (const void*)(a + 1));
}
void glq_glUniform3fv(GLint location, GLsizei count, const GLfloat * value)
{
   struct a_glUniform3fv *a;
   if (!glq_on)
   {
      glUniform3fv(location, count, value);
      return;
   }
   {
      const size_t bytes = count * 12;
      a = (struct a_glUniform3fv*)glq_add(x_glUniform3fv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   glq_commit();
}

struct a_glUniform3ui {
   GLint location;
   GLuint v0;
   GLuint v1;
   GLuint v2;
};
static void x_glUniform3ui(const void *p)
{
   const struct a_glUniform3ui *a = (const struct a_glUniform3ui*)p;
   (void)a;
   glUniform3ui(a->location, a->v0, a->v1, a->v2);
}
void glq_glUniform3ui(GLint location, GLuint v0, GLuint v1, GLuint v2)
{
   struct a_glUniform3ui *a;
   if (!glq_on)
   {
      glUniform3ui(location, v0, v1, v2);
      return;
   }
   a = (struct a_glUniform3ui*)glq_add(x_glUniform3ui, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   a->v2 = v2;
   glq_commit();
}

struct a_glUniform4f {
   GLint location;
   GLfloat v0;
   GLfloat v1;
   GLfloat v2;
   GLfloat v3;
};
static void x_glUniform4f(const void *p)
{
   const struct a_glUniform4f *a = (const struct a_glUniform4f*)p;
   (void)a;
   glUniform4f(a->location, a->v0, a->v1, a->v2, a->v3);
}
void glq_glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
{
   struct a_glUniform4f *a;
   if (!glq_on)
   {
      glUniform4f(location, v0, v1, v2, v3);
      return;
   }
   a = (struct a_glUniform4f*)glq_add(x_glUniform4f, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   a->v2 = v2;
   a->v3 = v3;
   glq_commit();
}

struct a_glUniform4fv {
   GLint location;
   GLsizei count;
   const GLfloat * value;
};
static void x_glUniform4fv(const void *p)
{
   const struct a_glUniform4fv *a = (const struct a_glUniform4fv*)p;
   (void)a;
   glUniform4fv(a->location, a->count, (const void*)(a + 1));
}
void glq_glUniform4fv(GLint location, GLsizei count, const GLfloat * value)
{
   struct a_glUniform4fv *a;
   if (!glq_on)
   {
      glUniform4fv(location, count, value);
      return;
   }
   {
      const size_t bytes = count * 16;
      a = (struct a_glUniform4fv*)glq_add(x_glUniform4fv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   glq_commit();
}

struct a_glUniform4i {
   GLint location;
   GLint v0;
   GLint v1;
   GLint v2;
   GLint v3;
};
static void x_glUniform4i(const void *p)
{
   const struct a_glUniform4i *a = (const struct a_glUniform4i*)p;
   (void)a;
   glUniform4i(a->location, a->v0, a->v1, a->v2, a->v3);
}
void glq_glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
{
   struct a_glUniform4i *a;
   if (!glq_on)
   {
      glUniform4i(location, v0, v1, v2, v3);
      return;
   }
   a = (struct a_glUniform4i*)glq_add(x_glUniform4i, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   a->v2 = v2;
   a->v3 = v3;
   glq_commit();
}

struct a_glUniform4ui {
   GLint location;
   GLuint v0;
   GLuint v1;
   GLuint v2;
   GLuint v3;
};
static void x_glUniform4ui(const void *p)
{
   const struct a_glUniform4ui *a = (const struct a_glUniform4ui*)p;
   (void)a;
   glUniform4ui(a->location, a->v0, a->v1, a->v2, a->v3);
}
void glq_glUniform4ui(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)
{
   struct a_glUniform4ui *a;
   if (!glq_on)
   {
      glUniform4ui(location, v0, v1, v2, v3);
      return;
   }
   a = (struct a_glUniform4ui*)glq_add(x_glUniform4ui, sizeof(*a));
   a->location = location;
   a->v0 = v0;
   a->v1 = v1;
   a->v2 = v2;
   a->v3 = v3;
   glq_commit();
}

struct a_glUniformBlockBinding {
   GLuint program;
   GLuint uniformBlockIndex;
   GLuint uniformBlockBinding;
};
static void x_glUniformBlockBinding(const void *p)
{
   const struct a_glUniformBlockBinding *a = (const struct a_glUniformBlockBinding*)p;
   (void)a;
   glUniformBlockBinding(a->program, a->uniformBlockIndex, a->uniformBlockBinding);
}
void glq_glUniformBlockBinding(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding)
{
   struct a_glUniformBlockBinding *a;
   if (!glq_on)
   {
      glUniformBlockBinding(program, uniformBlockIndex, uniformBlockBinding);
      return;
   }
   a = (struct a_glUniformBlockBinding*)glq_add(x_glUniformBlockBinding, sizeof(*a));
   a->program = program;
   a->uniformBlockIndex = uniformBlockIndex;
   a->uniformBlockBinding = uniformBlockBinding;
   glq_commit();
}

struct a_glUniformMatrix4fv {
   GLint location;
   GLsizei count;
   GLboolean transpose;
   const GLfloat * value;
};
static void x_glUniformMatrix4fv(const void *p)
{
   const struct a_glUniformMatrix4fv *a = (const struct a_glUniformMatrix4fv*)p;
   (void)a;
   glUniformMatrix4fv(a->location, a->count, a->transpose, (const void*)(a + 1));
}
void glq_glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value)
{
   struct a_glUniformMatrix4fv *a;
   if (!glq_on)
   {
      glUniformMatrix4fv(location, count, transpose, value);
      return;
   }
   {
      const size_t bytes = count * 64;
      a = (struct a_glUniformMatrix4fv*)glq_add(x_glUniformMatrix4fv, sizeof(*a) + bytes);
      memcpy(a + 1, value, bytes);
   }
   a->location = location;
   a->count = count;
   a->transpose = transpose;
   glq_commit();
}

struct s_glUnmapBuffer {
   GLenum target;
   GLboolean result;
};
static void y_glUnmapBuffer(void *p)
{
   struct s_glUnmapBuffer *a = (struct s_glUnmapBuffer*)p;
   (void)a;
   a->result = glUnmapBuffer(a->target);
}
GLboolean glq_glUnmapBuffer(GLenum target)
{
   struct s_glUnmapBuffer a;
   if (!glq_on)
   {
      return glUnmapBuffer(target);
   }
   a.target = target;
   glq_call(y_glUnmapBuffer, &a, "glUnmapBuffer");
   return a.result;
}

struct a_glUseProgram {
   GLuint program;
};
static void x_glUseProgram(const void *p)
{
   const struct a_glUseProgram *a = (const struct a_glUseProgram*)p;
   (void)a;
   glUseProgram(a->program);
}
void glq_glUseProgram(GLuint program)
{
   struct a_glUseProgram *a;
   if (!glq_on)
   {
      glUseProgram(program);
      return;
   }
   a = (struct a_glUseProgram*)glq_add(x_glUseProgram, sizeof(*a));
   a->program = program;
   glq_commit();
}

struct a_glValidateProgram {
   GLuint program;
};
static void x_glValidateProgram(const void *p)
{
   const struct a_glValidateProgram *a = (const struct a_glValidateProgram*)p;
   (void)a;
   glValidateProgram(a->program);
}
void glq_glValidateProgram(GLuint program)
{
   struct a_glValidateProgram *a;
   if (!glq_on)
   {
      glValidateProgram(program);
      return;
   }
   a = (struct a_glValidateProgram*)glq_add(x_glValidateProgram, sizeof(*a));
   a->program = program;
   glq_commit();
}

struct a_glVertexAttrib4f {
   GLuint index;
   GLfloat x;
   GLfloat y;
   GLfloat z;
   GLfloat w;
};
static void x_glVertexAttrib4f(const void *p)
{
   const struct a_glVertexAttrib4f *a = (const struct a_glVertexAttrib4f*)p;
   (void)a;
   glVertexAttrib4f(a->index, a->x, a->y, a->z, a->w);
}
void glq_glVertexAttrib4f(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w)
{
   struct a_glVertexAttrib4f *a;
   if (!glq_on)
   {
      glVertexAttrib4f(index, x, y, z, w);
      return;
   }
   a = (struct a_glVertexAttrib4f*)glq_add(x_glVertexAttrib4f, sizeof(*a));
   a->index = index;
   a->x = x;
   a->y = y;
   a->z = z;
   a->w = w;
   glq_commit();
}

struct a_glVertexAttrib4fv {
   GLuint index;
   const GLfloat * v;
};
static void x_glVertexAttrib4fv(const void *p)
{
   const struct a_glVertexAttrib4fv *a = (const struct a_glVertexAttrib4fv*)p;
   (void)a;
   glVertexAttrib4fv(a->index, (const void*)(a + 1));
}
void glq_glVertexAttrib4fv(GLuint index, const GLfloat * v)
{
   struct a_glVertexAttrib4fv *a;
   if (!glq_on)
   {
      glVertexAttrib4fv(index, v);
      return;
   }
   {
      const size_t bytes = 16;
      a = (struct a_glVertexAttrib4fv*)glq_add(x_glVertexAttrib4fv, sizeof(*a) + bytes);
      memcpy(a + 1, v, bytes);
   }
   a->index = index;
   glq_commit();
}

struct a_glVertexAttribIPointer {
   GLuint index;
   GLint size;
   GLenum type;
   GLsizei stride;
   const void * pointer;
};
static void x_glVertexAttribIPointer(const void *p)
{
   const struct a_glVertexAttribIPointer *a = (const struct a_glVertexAttribIPointer*)p;
   (void)a;
   glVertexAttribIPointer(a->index, a->size, a->type, a->stride, a->pointer);
}
void glq_glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const void * pointer)
{
   struct a_glVertexAttribIPointer *a;
   if (!glq_on)
   {
      glVertexAttribIPointer(index, size, type, stride, pointer);
      return;
   }
   a = (struct a_glVertexAttribIPointer*)glq_add(x_glVertexAttribIPointer, sizeof(*a));
   a->index = index;
   a->size = size;
   a->type = type;
   a->stride = stride;
   a->pointer = pointer;
   glq_commit();
}

struct a_glViewport {
   GLint x;
   GLint y;
   GLsizei width;
   GLsizei height;
};
static void x_glViewport(const void *p)
{
   const struct a_glViewport *a = (const struct a_glViewport*)p;
   (void)a;
   glViewport(a->x, a->y, a->width, a->height);
}
void glq_glViewport(GLint x, GLint y, GLsizei width, GLsizei height)
{
   struct a_glViewport *a;
   if (!glq_on)
   {
      glViewport(x, y, width, height);
      return;
   }
   a = (struct a_glViewport*)glq_add(x_glViewport, sizeof(*a));
   a->x = x;
   a->y = y;
   a->width = width;
   a->height = height;
   glq_commit();
}

struct a_glWaitSync {
   GLsync sync;
   GLbitfield flags;
   GLuint64 timeout;
};
static void x_glWaitSync(const void *p)
{
   const struct a_glWaitSync *a = (const struct a_glWaitSync*)p;
   (void)a;
   glWaitSync(a->sync, a->flags, a->timeout);
}
void glq_glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
{
   struct a_glWaitSync *a;
   if (!glq_on)
   {
      glWaitSync(sync, flags, timeout);
      return;
   }
   a = (struct a_glWaitSync*)glq_add(x_glWaitSync, sizeof(*a));
   a->sync = sync;
   a->flags = flags;
   a->timeout = timeout;
   glq_commit();
}

static void *known_proc(const char *name)
{
   if (!strcmp(name, "glActiveTexture")) return (void*)glq_glActiveTexture;
   if (!strcmp(name, "glAttachShader")) return (void*)glq_glAttachShader;
   if (!strcmp(name, "glBeginQuery")) return (void*)glq_glBeginQuery;
   if (!strcmp(name, "glBindAttribLocation")) return (void*)glq_glBindAttribLocation;
   if (!strcmp(name, "glBindBuffer")) return (void*)glq_glBindBuffer;
   if (!strcmp(name, "glBindBufferBase")) return (void*)glq_glBindBufferBase;
   if (!strcmp(name, "glBindFramebuffer")) return (void*)glq_glBindFramebuffer;
   if (!strcmp(name, "glBindImageTexture")) return (void*)glq_glBindImageTexture;
   if (!strcmp(name, "glBindRenderbuffer")) return (void*)glq_glBindRenderbuffer;
   if (!strcmp(name, "glBindSampler")) return (void*)glq_glBindSampler;
   if (!strcmp(name, "glBindTexture")) return (void*)glq_glBindTexture;
   if (!strcmp(name, "glBindVertexArray")) return (void*)glq_glBindVertexArray;
   if (!strcmp(name, "glBlendColor")) return (void*)glq_glBlendColor;
   if (!strcmp(name, "glBlendEquation")) return (void*)glq_glBlendEquation;
   if (!strcmp(name, "glBlendEquationSeparate")) return (void*)glq_glBlendEquationSeparate;
   if (!strcmp(name, "glBlendFunc")) return (void*)glq_glBlendFunc;
   if (!strcmp(name, "glBlendFuncSeparate")) return (void*)glq_glBlendFuncSeparate;
   if (!strcmp(name, "glBlitFramebuffer")) return (void*)glq_glBlitFramebuffer;
   if (!strcmp(name, "glBufferData")) return (void*)glq_glBufferData;
   if (!strcmp(name, "glBufferSubData")) return (void*)glq_glBufferSubData;
   if (!strcmp(name, "glCheckFramebufferStatus")) return (void*)glq_glCheckFramebufferStatus;
   if (!strcmp(name, "glClear")) return (void*)glq_glClear;
   if (!strcmp(name, "glClearBufferfi")) return (void*)glq_glClearBufferfi;
   if (!strcmp(name, "glClearBufferfv")) return (void*)glq_glClearBufferfv;
   if (!strcmp(name, "glClearColor")) return (void*)glq_glClearColor;
   if (!strcmp(name, "glClearDepthf")) return (void*)glq_glClearDepthf;
   if (!strcmp(name, "glClientWaitSync")) return (void*)glq_glClientWaitSync;
   if (!strcmp(name, "glColorMask")) return (void*)glq_glColorMask;
   if (!strcmp(name, "glCompileShader")) return (void*)glq_glCompileShader;
   if (!strcmp(name, "glCompressedTexImage2D")) return (void*)glq_glCompressedTexImage2D;
   if (!strcmp(name, "glCreateProgram")) return (void*)glq_glCreateProgram;
   if (!strcmp(name, "glCreateShader")) return (void*)glq_glCreateShader;
   if (!strcmp(name, "glCullFace")) return (void*)glq_glCullFace;
   if (!strcmp(name, "glDeleteBuffers")) return (void*)glq_glDeleteBuffers;
   if (!strcmp(name, "glDeleteFramebuffers")) return (void*)glq_glDeleteFramebuffers;
   if (!strcmp(name, "glDeleteProgram")) return (void*)glq_glDeleteProgram;
   if (!strcmp(name, "glDeleteQueries")) return (void*)glq_glDeleteQueries;
   if (!strcmp(name, "glDeleteRenderbuffers")) return (void*)glq_glDeleteRenderbuffers;
   if (!strcmp(name, "glDeleteShader")) return (void*)glq_glDeleteShader;
   if (!strcmp(name, "glDeleteSync")) return (void*)glq_glDeleteSync;
   if (!strcmp(name, "glDeleteTextures")) return (void*)glq_glDeleteTextures;
   if (!strcmp(name, "glDeleteVertexArrays")) return (void*)glq_glDeleteVertexArrays;
   if (!strcmp(name, "glDepthFunc")) return (void*)glq_glDepthFunc;
   if (!strcmp(name, "glDepthMask")) return (void*)glq_glDepthMask;
   if (!strcmp(name, "glDepthRangef")) return (void*)glq_glDepthRangef;
   if (!strcmp(name, "glDetachShader")) return (void*)glq_glDetachShader;
   if (!strcmp(name, "glDisable")) return (void*)glq_glDisable;
   if (!strcmp(name, "glDisableVertexAttribArray")) return (void*)glq_glDisableVertexAttribArray;
   if (!strcmp(name, "glDrawArrays")) return (void*)glq_glDrawArrays;
   if (!strcmp(name, "glDrawBuffers")) return (void*)glq_glDrawBuffers;
   if (!strcmp(name, "glDrawElements")) return (void*)glq_glDrawElements;
   if (!strcmp(name, "glEnable")) return (void*)glq_glEnable;
   if (!strcmp(name, "glEnableVertexAttribArray")) return (void*)glq_glEnableVertexAttribArray;
   if (!strcmp(name, "glEndQuery")) return (void*)glq_glEndQuery;
   if (!strcmp(name, "glFenceSync")) return (void*)glq_glFenceSync;
   if (!strcmp(name, "glFinish")) return (void*)glq_glFinish;
   if (!strcmp(name, "glFlush")) return (void*)glq_glFlush;
   if (!strcmp(name, "glFlushMappedBufferRange")) return (void*)glq_glFlushMappedBufferRange;
   if (!strcmp(name, "glFramebufferRenderbuffer")) return (void*)glq_glFramebufferRenderbuffer;
   if (!strcmp(name, "glFramebufferTexture2D")) return (void*)glq_glFramebufferTexture2D;
   if (!strcmp(name, "glFrontFace")) return (void*)glq_glFrontFace;
   if (!strcmp(name, "glGenBuffers")) return (void*)glq_glGenBuffers;
   if (!strcmp(name, "glGenFramebuffers")) return (void*)glq_glGenFramebuffers;
   if (!strcmp(name, "glGenQueries")) return (void*)glq_glGenQueries;
   if (!strcmp(name, "glGenRenderbuffers")) return (void*)glq_glGenRenderbuffers;
   if (!strcmp(name, "glGenSamplers")) return (void*)glq_glGenSamplers;
   if (!strcmp(name, "glGenTextures")) return (void*)glq_glGenTextures;
   if (!strcmp(name, "glGenVertexArrays")) return (void*)glq_glGenVertexArrays;
   if (!strcmp(name, "glGenerateMipmap")) return (void*)glq_glGenerateMipmap;
   if (!strcmp(name, "glGetActiveUniform")) return (void*)glq_glGetActiveUniform;
   if (!strcmp(name, "glGetActiveUniformBlockiv")) return (void*)glq_glGetActiveUniformBlockiv;
   if (!strcmp(name, "glGetActiveUniformsiv")) return (void*)glq_glGetActiveUniformsiv;
   if (!strcmp(name, "glGetAttribLocation")) return (void*)glq_glGetAttribLocation;
   if (!strcmp(name, "glGetError")) return (void*)glq_glGetError;
   if (!strcmp(name, "glGetFloatv")) return (void*)glq_glGetFloatv;
   if (!strcmp(name, "glGetFramebufferAttachmentParameteriv")) return (void*)glq_glGetFramebufferAttachmentParameteriv;
   if (!strcmp(name, "glGetInteger64v")) return (void*)glq_glGetInteger64v;
   if (!strcmp(name, "glGetIntegerv")) return (void*)glq_glGetIntegerv;
   if (!strcmp(name, "glGetProgramBinary")) return (void*)glq_glGetProgramBinary;
   if (!strcmp(name, "glGetProgramInfoLog")) return (void*)glq_glGetProgramInfoLog;
   if (!strcmp(name, "glGetProgramiv")) return (void*)glq_glGetProgramiv;
   if (!strcmp(name, "glGetQueryObjectuiv")) return (void*)glq_glGetQueryObjectuiv;
   if (!strcmp(name, "glGetShaderInfoLog")) return (void*)glq_glGetShaderInfoLog;
   if (!strcmp(name, "glGetShaderiv")) return (void*)glq_glGetShaderiv;
   if (!strcmp(name, "glGetString")) return (void*)glq_glGetString;
   if (!strcmp(name, "glGetStringi")) return (void*)glq_glGetStringi;
   if (!strcmp(name, "glGetUniformBlockIndex")) return (void*)glq_glGetUniformBlockIndex;
   if (!strcmp(name, "glGetUniformIndices")) return (void*)glq_glGetUniformIndices;
   if (!strcmp(name, "glGetUniformLocation")) return (void*)glq_glGetUniformLocation;
   if (!strcmp(name, "glInvalidateFramebuffer")) return (void*)glq_glInvalidateFramebuffer;
   if (!strcmp(name, "glIsProgram")) return (void*)glq_glIsProgram;
   if (!strcmp(name, "glLineWidth")) return (void*)glq_glLineWidth;
   if (!strcmp(name, "glLinkProgram")) return (void*)glq_glLinkProgram;
   if (!strcmp(name, "glMapBufferRange")) return (void*)glq_glMapBufferRange;
   if (!strcmp(name, "glMemoryBarrier")) return (void*)glq_glMemoryBarrier;
   if (!strcmp(name, "glPixelStorei")) return (void*)glq_glPixelStorei;
   if (!strcmp(name, "glPolygonOffset")) return (void*)glq_glPolygonOffset;
   if (!strcmp(name, "glProgramBinary")) return (void*)glq_glProgramBinary;
   if (!strcmp(name, "glProgramParameteri")) return (void*)glq_glProgramParameteri;
   if (!strcmp(name, "glReadBuffer")) return (void*)glq_glReadBuffer;
   if (!strcmp(name, "glReadPixels")) return (void*)glq_glReadPixels;
   if (!strcmp(name, "glRenderbufferStorage")) return (void*)glq_glRenderbufferStorage;
   if (!strcmp(name, "glRenderbufferStorageMultisample")) return (void*)glq_glRenderbufferStorageMultisample;
   if (!strcmp(name, "glSamplerParameteri")) return (void*)glq_glSamplerParameteri;
   if (!strcmp(name, "glScissor")) return (void*)glq_glScissor;
   if (!strcmp(name, "glShaderSource")) return (void*)glq_glShaderSource;
   if (!strcmp(name, "glStencilFunc")) return (void*)glq_glStencilFunc;
   if (!strcmp(name, "glStencilMask")) return (void*)glq_glStencilMask;
   if (!strcmp(name, "glStencilOp")) return (void*)glq_glStencilOp;
   if (!strcmp(name, "glTexImage2D")) return (void*)glq_glTexImage2D;
   if (!strcmp(name, "glTexImage3D")) return (void*)glq_glTexImage3D;
   if (!strcmp(name, "glTexParameterf")) return (void*)glq_glTexParameterf;
   if (!strcmp(name, "glTexParameteri")) return (void*)glq_glTexParameteri;
   if (!strcmp(name, "glTexStorage2D")) return (void*)glq_glTexStorage2D;
   if (!strcmp(name, "glTexSubImage2D")) return (void*)glq_glTexSubImage2D;
   if (!strcmp(name, "glUniform1f")) return (void*)glq_glUniform1f;
   if (!strcmp(name, "glUniform1fv")) return (void*)glq_glUniform1fv;
   if (!strcmp(name, "glUniform1i")) return (void*)glq_glUniform1i;
   if (!strcmp(name, "glUniform1iv")) return (void*)glq_glUniform1iv;
   if (!strcmp(name, "glUniform1ui")) return (void*)glq_glUniform1ui;
   if (!strcmp(name, "glUniform2f")) return (void*)glq_glUniform2f;
   if (!strcmp(name, "glUniform2fv")) return (void*)glq_glUniform2fv;
   if (!strcmp(name, "glUniform2i")) return (void*)glq_glUniform2i;
   if (!strcmp(name, "glUniform2iv")) return (void*)glq_glUniform2iv;
   if (!strcmp(name, "glUniform2ui")) return (void*)glq_glUniform2ui;
   if (!strcmp(name, "glUniform2uiv")) return (void*)glq_glUniform2uiv;
   if (!strcmp(name, "glUniform3f")) return (void*)glq_glUniform3f;
   if (!strcmp(name, "glUniform3fv")) return (void*)glq_glUniform3fv;
   if (!strcmp(name, "glUniform3ui")) return (void*)glq_glUniform3ui;
   if (!strcmp(name, "glUniform4f")) return (void*)glq_glUniform4f;
   if (!strcmp(name, "glUniform4fv")) return (void*)glq_glUniform4fv;
   if (!strcmp(name, "glUniform4i")) return (void*)glq_glUniform4i;
   if (!strcmp(name, "glUniform4ui")) return (void*)glq_glUniform4ui;
   if (!strcmp(name, "glUniformBlockBinding")) return (void*)glq_glUniformBlockBinding;
   if (!strcmp(name, "glUniformMatrix4fv")) return (void*)glq_glUniformMatrix4fv;
   if (!strcmp(name, "glUnmapBuffer")) return (void*)glq_glUnmapBuffer;
   if (!strcmp(name, "glUseProgram")) return (void*)glq_glUseProgram;
   if (!strcmp(name, "glValidateProgram")) return (void*)glq_glValidateProgram;
   if (!strcmp(name, "glVertexAttrib4f")) return (void*)glq_glVertexAttrib4f;
   if (!strcmp(name, "glVertexAttrib4fv")) return (void*)glq_glVertexAttrib4fv;
   if (!strcmp(name, "glVertexAttribIPointer")) return (void*)glq_glVertexAttribIPointer;
   if (!strcmp(name, "glVertexAttribPointer")) return (void*)glq_glVertexAttribPointer;
   if (!strcmp(name, "glViewport")) return (void*)glq_glViewport;
   if (!strcmp(name, "glWaitSync")) return (void*)glq_glWaitSync;
   return NULL;
}
