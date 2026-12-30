/* Written by glq_gen.py. Do not edit. */
#ifndef GLQ_NAMES_H
#define GLQ_NAMES_H

void glq_glActiveTexture(GLenum texture);
void glq_glAttachShader(GLuint program, GLuint shader);
void glq_glBeginQuery(GLenum target, GLuint id);
void glq_glBindAttribLocation(GLuint program, GLuint index, const GLchar * name);
void glq_glBindBuffer(GLenum target, GLuint buffer);
void glq_glBindBufferBase(GLenum target, GLuint index, GLuint buffer);
void glq_glBindFramebuffer(GLenum target, GLuint framebuffer);
void glq_glBindImageTexture(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format);
void glq_glBindRenderbuffer(GLenum target, GLuint renderbuffer);
void glq_glBindSampler(GLuint unit, GLuint sampler);
void glq_glBindTexture(GLenum target, GLuint texture);
void glq_glBindVertexArray(GLuint array);
void glq_glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
void glq_glBlendEquation(GLenum mode);
void glq_glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha);
void glq_glBlendFunc(GLenum sfactor, GLenum dfactor);
void glq_glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha);
void glq_glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
void glq_glBufferData(GLenum target, GLsizeiptr size, const void * data, GLenum usage);
void glq_glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void * data);
GLenum glq_glCheckFramebufferStatus(GLenum target);
void glq_glClear(GLbitfield mask);
void glq_glClearBufferfi(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil);
void glq_glClearBufferfv(GLenum buffer, GLint drawbuffer, const GLfloat * value);
void glq_glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
void glq_glClearDepthf(GLfloat d);
GLenum glq_glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout);
void glq_glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha);
void glq_glCompileShader(GLuint shader);
void glq_glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void * data);
GLuint glq_glCreateProgram(void);
GLuint glq_glCreateShader(GLenum type);
void glq_glCullFace(GLenum mode);
void glq_glDeleteBuffers(GLsizei n, const GLuint * buffers);
void glq_glDeleteFramebuffers(GLsizei n, const GLuint * framebuffers);
void glq_glDeleteProgram(GLuint program);
void glq_glDeleteQueries(GLsizei n, const GLuint * ids);
void glq_glDeleteRenderbuffers(GLsizei n, const GLuint * renderbuffers);
void glq_glDeleteShader(GLuint shader);
void glq_glDeleteSync(GLsync sync);
void glq_glDeleteTextures(GLsizei n, const GLuint * textures);
void glq_glDeleteVertexArrays(GLsizei n, const GLuint * arrays);
void glq_glDepthFunc(GLenum func);
void glq_glDepthMask(GLboolean flag);
void glq_glDepthRangef(GLfloat n, GLfloat f);
void glq_glDetachShader(GLuint program, GLuint shader);
void glq_glDisable(GLenum cap);
void glq_glDisableVertexAttribArray(GLuint index);
void glq_glDrawArrays(GLenum mode, GLint first, GLsizei count);
void glq_glDrawBuffers(GLsizei n, const GLenum * bufs);
void glq_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void * indices);
void glq_glEnable(GLenum cap);
void glq_glEnableVertexAttribArray(GLuint index);
void glq_glEndQuery(GLenum target);
GLsync glq_glFenceSync(GLenum condition, GLbitfield flags);
void glq_glFinish(void);
void glq_glFlush(void);
void glq_glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length);
void glq_glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
void glq_glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
void glq_glFrontFace(GLenum mode);
void glq_glGenBuffers(GLsizei n, GLuint * buffers);
void glq_glGenFramebuffers(GLsizei n, GLuint * framebuffers);
void glq_glGenQueries(GLsizei n, GLuint * ids);
void glq_glGenRenderbuffers(GLsizei n, GLuint * renderbuffers);
void glq_glGenSamplers(GLsizei count, GLuint * samplers);
void glq_glGenTextures(GLsizei n, GLuint * textures);
void glq_glGenVertexArrays(GLsizei n, GLuint * arrays);
void glq_glGenerateMipmap(GLenum target);
void glq_glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei * length, GLint * size, GLenum * type, GLchar * name);
void glq_glGetActiveUniformBlockiv(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint * params);
void glq_glGetActiveUniformsiv(GLuint program, GLsizei uniformCount, const GLuint * uniformIndices, GLenum pname, GLint * params);
GLint glq_glGetAttribLocation(GLuint program, const GLchar * name);
GLenum glq_glGetError(void);
void glq_glGetFloatv(GLenum pname, GLfloat * data);
void glq_glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint * params);
void glq_glGetInteger64v(GLenum pname, GLint64 * data);
void glq_glGetIntegerv(GLenum pname, GLint * data);
void glq_glGetProgramBinary(GLuint program, GLsizei bufSize, GLsizei * length, GLenum * binaryFormat, void * binary);
void glq_glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei * length, GLchar * infoLog);
void glq_glGetProgramiv(GLuint program, GLenum pname, GLint * params);
void glq_glGetQueryObjectuiv(GLuint id, GLenum pname, GLuint * params);
void glq_glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei * length, GLchar * infoLog);
void glq_glGetShaderiv(GLuint shader, GLenum pname, GLint * params);
const GLubyte * glq_glGetString(GLenum name);
const GLubyte * glq_glGetStringi(GLenum name, GLuint index);
GLuint glq_glGetUniformBlockIndex(GLuint program, const GLchar * uniformBlockName);
void glq_glGetUniformIndices(GLuint program, GLsizei uniformCount, const GLchar *const* uniformNames, GLuint * uniformIndices);
GLint glq_glGetUniformLocation(GLuint program, const GLchar * name);
void glq_glInvalidateFramebuffer(GLenum target, GLsizei numAttachments, const GLenum * attachments);
GLboolean glq_glIsProgram(GLuint program);
void glq_glLineWidth(GLfloat width);
void glq_glLinkProgram(GLuint program);
void * glq_glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access);
void glq_glMemoryBarrier(GLbitfield barriers);
void glq_glPixelStorei(GLenum pname, GLint param);
void glq_glPolygonOffset(GLfloat factor, GLfloat units);
void glq_glProgramBinary(GLuint program, GLenum binaryFormat, const void * binary, GLsizei length);
void glq_glProgramParameteri(GLuint program, GLenum pname, GLint value);
void glq_glReadBuffer(GLenum src);
void glq_glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void * pixels);
void glq_glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height);
void glq_glRenderbufferStorageMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height);
void glq_glSamplerParameteri(GLuint sampler, GLenum pname, GLint param);
void glq_glScissor(GLint x, GLint y, GLsizei width, GLsizei height);
void glq_glShaderSource(GLuint shader, GLsizei count, const GLchar *const* string, const GLint * length);
void glq_glStencilFunc(GLenum func, GLint ref, GLuint mask);
void glq_glStencilMask(GLuint mask);
void glq_glStencilOp(GLenum fail, GLenum zfail, GLenum zpass);
void glq_glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void * pixels);
void glq_glTexImage3D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void * pixels);
void glq_glTexParameterf(GLenum target, GLenum pname, GLfloat param);
void glq_glTexParameteri(GLenum target, GLenum pname, GLint param);
void glq_glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);
void glq_glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void * pixels);
void glq_glUniform1f(GLint location, GLfloat v0);
void glq_glUniform1fv(GLint location, GLsizei count, const GLfloat * value);
void glq_glUniform1i(GLint location, GLint v0);
void glq_glUniform1iv(GLint location, GLsizei count, const GLint * value);
void glq_glUniform1ui(GLint location, GLuint v0);
void glq_glUniform2f(GLint location, GLfloat v0, GLfloat v1);
void glq_glUniform2fv(GLint location, GLsizei count, const GLfloat * value);
void glq_glUniform2i(GLint location, GLint v0, GLint v1);
void glq_glUniform2iv(GLint location, GLsizei count, const GLint * value);
void glq_glUniform2ui(GLint location, GLuint v0, GLuint v1);
void glq_glUniform2uiv(GLint location, GLsizei count, const GLuint * value);
void glq_glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
void glq_glUniform3fv(GLint location, GLsizei count, const GLfloat * value);
void glq_glUniform3ui(GLint location, GLuint v0, GLuint v1, GLuint v2);
void glq_glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
void glq_glUniform4fv(GLint location, GLsizei count, const GLfloat * value);
void glq_glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3);
void glq_glUniform4ui(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3);
void glq_glUniformBlockBinding(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding);
void glq_glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat * value);
GLboolean glq_glUnmapBuffer(GLenum target);
void glq_glUseProgram(GLuint program);
void glq_glValidateProgram(GLuint program);
void glq_glVertexAttrib4f(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w);
void glq_glVertexAttrib4fv(GLuint index, const GLfloat * v);
void glq_glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const void * pointer);
void glq_glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void * pointer);
void glq_glViewport(GLint x, GLint y, GLsizei width, GLsizei height);
void glq_glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout);

#ifndef GLQ_REAL
#undef glActiveTexture
#define glActiveTexture glq_glActiveTexture
#undef glAttachShader
#define glAttachShader glq_glAttachShader
#undef glBeginQuery
#define glBeginQuery glq_glBeginQuery
#undef glBindAttribLocation
#define glBindAttribLocation glq_glBindAttribLocation
#undef glBindBuffer
#define glBindBuffer glq_glBindBuffer
#undef glBindBufferBase
#define glBindBufferBase glq_glBindBufferBase
#undef glBindFramebuffer
#define glBindFramebuffer glq_glBindFramebuffer
#undef glBindImageTexture
#define glBindImageTexture glq_glBindImageTexture
#undef glBindRenderbuffer
#define glBindRenderbuffer glq_glBindRenderbuffer
#undef glBindSampler
#define glBindSampler glq_glBindSampler
#undef glBindTexture
#define glBindTexture glq_glBindTexture
#undef glBindVertexArray
#define glBindVertexArray glq_glBindVertexArray
#undef glBlendColor
#define glBlendColor glq_glBlendColor
#undef glBlendEquation
#define glBlendEquation glq_glBlendEquation
#undef glBlendEquationSeparate
#define glBlendEquationSeparate glq_glBlendEquationSeparate
#undef glBlendFunc
#define glBlendFunc glq_glBlendFunc
#undef glBlendFuncSeparate
#define glBlendFuncSeparate glq_glBlendFuncSeparate
#undef glBlitFramebuffer
#define glBlitFramebuffer glq_glBlitFramebuffer
#undef glBufferData
#define glBufferData glq_glBufferData
#undef glBufferSubData
#define glBufferSubData glq_glBufferSubData
#undef glCheckFramebufferStatus
#define glCheckFramebufferStatus glq_glCheckFramebufferStatus
#undef glClear
#define glClear glq_glClear
#undef glClearBufferfi
#define glClearBufferfi glq_glClearBufferfi
#undef glClearBufferfv
#define glClearBufferfv glq_glClearBufferfv
#undef glClearColor
#define glClearColor glq_glClearColor
#undef glClearDepthf
#define glClearDepthf glq_glClearDepthf
#undef glClientWaitSync
#define glClientWaitSync glq_glClientWaitSync
#undef glColorMask
#define glColorMask glq_glColorMask
#undef glCompileShader
#define glCompileShader glq_glCompileShader
#undef glCompressedTexImage2D
#define glCompressedTexImage2D glq_glCompressedTexImage2D
#undef glCreateProgram
#define glCreateProgram glq_glCreateProgram
#undef glCreateShader
#define glCreateShader glq_glCreateShader
#undef glCullFace
#define glCullFace glq_glCullFace
#undef glDeleteBuffers
#define glDeleteBuffers glq_glDeleteBuffers
#undef glDeleteFramebuffers
#define glDeleteFramebuffers glq_glDeleteFramebuffers
#undef glDeleteProgram
#define glDeleteProgram glq_glDeleteProgram
#undef glDeleteQueries
#define glDeleteQueries glq_glDeleteQueries
#undef glDeleteRenderbuffers
#define glDeleteRenderbuffers glq_glDeleteRenderbuffers
#undef glDeleteShader
#define glDeleteShader glq_glDeleteShader
#undef glDeleteSync
#define glDeleteSync glq_glDeleteSync
#undef glDeleteTextures
#define glDeleteTextures glq_glDeleteTextures
#undef glDeleteVertexArrays
#define glDeleteVertexArrays glq_glDeleteVertexArrays
#undef glDepthFunc
#define glDepthFunc glq_glDepthFunc
#undef glDepthMask
#define glDepthMask glq_glDepthMask
#undef glDepthRangef
#define glDepthRangef glq_glDepthRangef
#undef glDetachShader
#define glDetachShader glq_glDetachShader
#undef glDisable
#define glDisable glq_glDisable
#undef glDisableVertexAttribArray
#define glDisableVertexAttribArray glq_glDisableVertexAttribArray
#undef glDrawArrays
#define glDrawArrays glq_glDrawArrays
#undef glDrawBuffers
#define glDrawBuffers glq_glDrawBuffers
#undef glDrawElements
#define glDrawElements glq_glDrawElements
#undef glEnable
#define glEnable glq_glEnable
#undef glEnableVertexAttribArray
#define glEnableVertexAttribArray glq_glEnableVertexAttribArray
#undef glEndQuery
#define glEndQuery glq_glEndQuery
#undef glFenceSync
#define glFenceSync glq_glFenceSync
#undef glFinish
#define glFinish glq_glFinish
#undef glFlush
#define glFlush glq_glFlush
#undef glFlushMappedBufferRange
#define glFlushMappedBufferRange glq_glFlushMappedBufferRange
#undef glFramebufferRenderbuffer
#define glFramebufferRenderbuffer glq_glFramebufferRenderbuffer
#undef glFramebufferTexture2D
#define glFramebufferTexture2D glq_glFramebufferTexture2D
#undef glFrontFace
#define glFrontFace glq_glFrontFace
#undef glGenBuffers
#define glGenBuffers glq_glGenBuffers
#undef glGenFramebuffers
#define glGenFramebuffers glq_glGenFramebuffers
#undef glGenQueries
#define glGenQueries glq_glGenQueries
#undef glGenRenderbuffers
#define glGenRenderbuffers glq_glGenRenderbuffers
#undef glGenSamplers
#define glGenSamplers glq_glGenSamplers
#undef glGenTextures
#define glGenTextures glq_glGenTextures
#undef glGenVertexArrays
#define glGenVertexArrays glq_glGenVertexArrays
#undef glGenerateMipmap
#define glGenerateMipmap glq_glGenerateMipmap
#undef glGetActiveUniform
#define glGetActiveUniform glq_glGetActiveUniform
#undef glGetActiveUniformBlockiv
#define glGetActiveUniformBlockiv glq_glGetActiveUniformBlockiv
#undef glGetActiveUniformsiv
#define glGetActiveUniformsiv glq_glGetActiveUniformsiv
#undef glGetAttribLocation
#define glGetAttribLocation glq_glGetAttribLocation
#undef glGetError
#define glGetError glq_glGetError
#undef glGetFloatv
#define glGetFloatv glq_glGetFloatv
#undef glGetFramebufferAttachmentParameteriv
#define glGetFramebufferAttachmentParameteriv glq_glGetFramebufferAttachmentParameteriv
#undef glGetInteger64v
#define glGetInteger64v glq_glGetInteger64v
#undef glGetIntegerv
#define glGetIntegerv glq_glGetIntegerv
#undef glGetProgramBinary
#define glGetProgramBinary glq_glGetProgramBinary
#undef glGetProgramInfoLog
#define glGetProgramInfoLog glq_glGetProgramInfoLog
#undef glGetProgramiv
#define glGetProgramiv glq_glGetProgramiv
#undef glGetQueryObjectuiv
#define glGetQueryObjectuiv glq_glGetQueryObjectuiv
#undef glGetShaderInfoLog
#define glGetShaderInfoLog glq_glGetShaderInfoLog
#undef glGetShaderiv
#define glGetShaderiv glq_glGetShaderiv
#undef glGetString
#define glGetString glq_glGetString
#undef glGetStringi
#define glGetStringi glq_glGetStringi
#undef glGetUniformBlockIndex
#define glGetUniformBlockIndex glq_glGetUniformBlockIndex
#undef glGetUniformIndices
#define glGetUniformIndices glq_glGetUniformIndices
#undef glGetUniformLocation
#define glGetUniformLocation glq_glGetUniformLocation
#undef glInvalidateFramebuffer
#define glInvalidateFramebuffer glq_glInvalidateFramebuffer
#undef glIsProgram
#define glIsProgram glq_glIsProgram
#undef glLineWidth
#define glLineWidth glq_glLineWidth
#undef glLinkProgram
#define glLinkProgram glq_glLinkProgram
#undef glMapBufferRange
#define glMapBufferRange glq_glMapBufferRange
#undef glMemoryBarrier
#define glMemoryBarrier glq_glMemoryBarrier
#undef glPixelStorei
#define glPixelStorei glq_glPixelStorei
#undef glPolygonOffset
#define glPolygonOffset glq_glPolygonOffset
#undef glProgramBinary
#define glProgramBinary glq_glProgramBinary
#undef glProgramParameteri
#define glProgramParameteri glq_glProgramParameteri
#undef glReadBuffer
#define glReadBuffer glq_glReadBuffer
#undef glReadPixels
#define glReadPixels glq_glReadPixels
#undef glRenderbufferStorage
#define glRenderbufferStorage glq_glRenderbufferStorage
#undef glRenderbufferStorageMultisample
#define glRenderbufferStorageMultisample glq_glRenderbufferStorageMultisample
#undef glSamplerParameteri
#define glSamplerParameteri glq_glSamplerParameteri
#undef glScissor
#define glScissor glq_glScissor
#undef glShaderSource
#define glShaderSource glq_glShaderSource
#undef glStencilFunc
#define glStencilFunc glq_glStencilFunc
#undef glStencilMask
#define glStencilMask glq_glStencilMask
#undef glStencilOp
#define glStencilOp glq_glStencilOp
#undef glTexImage2D
#define glTexImage2D glq_glTexImage2D
#undef glTexImage3D
#define glTexImage3D glq_glTexImage3D
#undef glTexParameterf
#define glTexParameterf glq_glTexParameterf
#undef glTexParameteri
#define glTexParameteri glq_glTexParameteri
#undef glTexStorage2D
#define glTexStorage2D glq_glTexStorage2D
#undef glTexSubImage2D
#define glTexSubImage2D glq_glTexSubImage2D
#undef glUniform1f
#define glUniform1f glq_glUniform1f
#undef glUniform1fv
#define glUniform1fv glq_glUniform1fv
#undef glUniform1i
#define glUniform1i glq_glUniform1i
#undef glUniform1iv
#define glUniform1iv glq_glUniform1iv
#undef glUniform1ui
#define glUniform1ui glq_glUniform1ui
#undef glUniform2f
#define glUniform2f glq_glUniform2f
#undef glUniform2fv
#define glUniform2fv glq_glUniform2fv
#undef glUniform2i
#define glUniform2i glq_glUniform2i
#undef glUniform2iv
#define glUniform2iv glq_glUniform2iv
#undef glUniform2ui
#define glUniform2ui glq_glUniform2ui
#undef glUniform2uiv
#define glUniform2uiv glq_glUniform2uiv
#undef glUniform3f
#define glUniform3f glq_glUniform3f
#undef glUniform3fv
#define glUniform3fv glq_glUniform3fv
#undef glUniform3ui
#define glUniform3ui glq_glUniform3ui
#undef glUniform4f
#define glUniform4f glq_glUniform4f
#undef glUniform4fv
#define glUniform4fv glq_glUniform4fv
#undef glUniform4i
#define glUniform4i glq_glUniform4i
#undef glUniform4ui
#define glUniform4ui glq_glUniform4ui
#undef glUniformBlockBinding
#define glUniformBlockBinding glq_glUniformBlockBinding
#undef glUniformMatrix4fv
#define glUniformMatrix4fv glq_glUniformMatrix4fv
#undef glUnmapBuffer
#define glUnmapBuffer glq_glUnmapBuffer
#undef glUseProgram
#define glUseProgram glq_glUseProgram
#undef glValidateProgram
#define glValidateProgram glq_glValidateProgram
#undef glVertexAttrib4f
#define glVertexAttrib4f glq_glVertexAttrib4f
#undef glVertexAttrib4fv
#define glVertexAttrib4fv glq_glVertexAttrib4fv
#undef glVertexAttribIPointer
#define glVertexAttribIPointer glq_glVertexAttribIPointer
#undef glVertexAttribPointer
#define glVertexAttribPointer glq_glVertexAttribPointer
#undef glViewport
#define glViewport glq_glViewport
#undef glWaitSync
#define glWaitSync glq_glWaitSync
#endif

#endif
