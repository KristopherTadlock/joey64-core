#!/usr/bin/env python3
"""glq_gen.py <gl31.h>: writes glq_calls.h (next to this file) and include/glsm/glq_names.h, the queued versions of the GL
functions glsm uses. Run it again when glsm starts using another GL function: add its name below."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
# Written by hand in glq.c.
OWN = """glBindBuffer glBindVertexArray glBufferData glBufferSubData glDrawArrays glDrawElements glVertexAttribPointer
glEnableVertexAttribArray glDisableVertexAttribArray glPixelStorei glTexImage2D glTexSubImage2D glReadPixels
glGenTextures glGenBuffers glGenFramebuffers glGenRenderbuffers glGenVertexArrays glGetError""".split()
# Pointers to a known number of values: the bytes they take.
DATA = {
    'glUniform1fv': 'count * 4', 'glUniform1iv': 'count * 4', 'glUniform2fv': 'count * 8', 'glUniform2iv': 'count * 8',
    'glUniform2uiv': 'count * 8', 'glUniform3fv': 'count * 12', 'glUniform4fv': 'count * 16', 'glUniformMatrix4fv': 'count * 64',
    'glVertexAttrib4fv': '16', 'glClearBufferfv': 'buffer == GL_DEPTH ? 4 : 16', 'glDrawBuffers': 'n * 4',
    'glDeleteTextures': 'n * 4', 'glDeleteBuffers': 'n * 4', 'glDeleteFramebuffers': 'n * 4', 'glDeleteRenderbuffers': 'n * 4',
    'glDeleteVertexArrays': 'n * 4', 'glDeleteQueries': 'n * 4', 'glInvalidateFramebuffer': 'numAttachments * 4',
}
# Pointers that are offsets into a bound buffer, or handles.
PLAIN = 'glVertexAttribIPointer glDeleteSync glWaitSync'.split()
NAMES = """glActiveTexture glAttachShader glBeginQuery glBindAttribLocation glBindBuffer glBindBufferBase glBindFramebuffer
glBindImageTexture glBindRenderbuffer glBindSampler glBindTexture glBindVertexArray glBlendColor glBlendEquation glBlendEquationSeparate
glBlendFunc glBlendFuncSeparate glBlitFramebuffer glBufferData glBufferSubData glCheckFramebufferStatus glClear glClearBufferfi
glClearBufferfv glClearColor glClearDepthf glClientWaitSync glColorMask glCompileShader glCompressedTexImage2D glCreateProgram
glCreateShader glCullFace glDeleteBuffers glDeleteFramebuffers glDeleteProgram glDeleteQueries glDeleteRenderbuffers glDeleteShader
glDeleteSync glDeleteTextures glDeleteVertexArrays glDepthFunc glDepthMask glDepthRangef glDetachShader glDisable
glDisableVertexAttribArray glDrawArrays glDrawBuffers glDrawElements glEnable glEnableVertexAttribArray glEndQuery glFenceSync glFinish
glFlush glFlushMappedBufferRange glFramebufferRenderbuffer glFramebufferTexture2D glFrontFace glGenBuffers glGenFramebuffers
glGenQueries glGenRenderbuffers glGenSamplers glGenTextures glGenVertexArrays glGenerateMipmap glGetActiveUniform
glGetActiveUniformBlockiv glGetActiveUniformsiv glGetAttribLocation glGetError glGetFloatv glGetFramebufferAttachmentParameteriv
glGetInteger64v glGetIntegerv glGetProgramBinary glGetProgramInfoLog glGetProgramiv glGetQueryObjectuiv glGetShaderInfoLog
glGetShaderiv glGetString glGetStringi glGetUniformBlockIndex glGetUniformIndices glGetUniformLocation glInvalidateFramebuffer
glIsProgram glLineWidth glLinkProgram glMapBufferRange glMemoryBarrier glPixelStorei glPolygonOffset glProgramBinary
glProgramParameteri glReadBuffer glReadPixels glRenderbufferStorage glRenderbufferStorageMultisample glSamplerParameteri glScissor
glShaderSource glStencilFunc glStencilMask glStencilOp glTexImage2D glTexImage3D glTexParameterf glTexParameteri glTexStorage2D
glTexSubImage2D glUniform1f glUniform1fv glUniform1i glUniform1iv glUniform1ui glUniform2f glUniform2fv glUniform2i glUniform2iv
glUniform2ui glUniform2uiv glUniform3f glUniform3fv glUniform3ui glUniform4f glUniform4fv glUniform4i glUniform4ui
glUniformBlockBinding glUniformMatrix4fv glUnmapBuffer glUseProgram glValidateProgram glVertexAttrib4f glVertexAttrib4fv
glVertexAttribIPointer glVertexAttribPointer glViewport glWaitSync""".split()

protos = {}
for m in re.finditer(r'GL_APICALL\s+(.*?)\s*GL_APIENTRY\s+(gl\w+)\s*\((.*?)\);', open(sys.argv[1]).read(), re.S):
    args = []
    if m.group(3).strip() != 'void':
        for a in m.group(3).split(','):
            k = re.match(r'(.*?)(\w+)$', a.strip(), re.S)
            args.append((k.group(1).strip(), k.group(2)))
    protos[m.group(2)] = (m.group(1), args)

body, header = [], []
for name in NAMES:
    ret, args = protos[name]
    decl = ', '.join('%s %s' % a for a in args) or 'void'
    call = ', '.join(a for _, a in args)
    header.append('%s glq_%s(%s);' % (ret, name, decl))
    if name in OWN:
        continue
    pointers = [a for t, a in args if '*' in t]
    fields = ''.join('   %s %s;\n' % a for a in args)
    if ret == 'void' and (not pointers or name in PLAIN or name in DATA) and name != 'glFinish':
        data = DATA.get(name)
        out = ', '.join('(const void*)(a + 1)' if data and a == pointers[0] else 'a->' + a for _, a in args)
        body.append('struct a_%s {\n%s};' % (name, fields or '   int none;\n'))
        body.append('static void x_%s(const void *p)\n{\n   const struct a_%s *a = (const struct a_%s*)p;\n   (void)a;\n   %s(%s);\n}' % (name, name, name, name, out))
        body.append('void glq_%s(%s)\n{\n   struct a_%s *a;\n   if (!glq_on)\n   {\n      %s(%s);\n      return;\n   }' % (name, decl, name, name, call))
        if data:
            body.append('   {\n      const size_t bytes = %s;\n      a = (struct a_%s*)glq_add(x_%s, sizeof(*a) + bytes);\n      memcpy(a + 1, %s, bytes);\n   }' % (data, name, name, pointers[0]))
        else:
            body.append('   a = (struct a_%s*)glq_add(x_%s, sizeof(*a));' % (name, name))
        body += ['   a->%s = %s;' % (a, a) for _, a in args if not (data and a == pointers[0])]
        if not args:
            body.append('   (void)a;')
        body.append('   glq_commit();\n}\n')
    else:
        res = '' if ret == 'void' else '   %s result;\n' % ret
        body.append('struct s_%s {\n%s%s};' % (name, fields, res or ('' if fields else '   int none;\n')))
        body.append('static void y_%s(void *p)\n{\n   struct s_%s *a = (struct s_%s*)p;\n   (void)a;\n   %s%s(%s);\n}' % (
            name, name, name, 'a->result = ' if res else '', name, ', '.join('a->' + a for _, a in args)))
        body.append('%s glq_%s(%s)\n{\n   struct s_%s a;\n   if (!glq_on)\n   {\n      %s%s(%s);%s\n   }' % (
            ret, name, decl, name, 'return ' if res else '', name, call, '' if res else '\n      return;'))
        body += ['   a.%s = %s;' % (a, a) for _, a in args]
        body.append('   glq_call(y_%s, &a, "%s");%s\n}\n' % (name, name, '\n   return a.result;' if res else ''))

body.append('static void *known_proc(const char *name)\n{')
for name in NAMES:
    body.append('   if (!strcmp(name, "%s")) return (void*)glq_%s;' % (name, name))
body.append('   return NULL;\n}\n')

note = '/* Written by glq_gen.py. Do not edit. */\n'
open(os.path.join(HERE, 'glq_calls.h'), 'w', newline='\n').write(note + '\n'.join(body))
open(os.path.join(HERE, '..', 'include', 'glsm', 'glq_names.h'), 'w', newline='\n').write(
    note + '#ifndef GLQ_NAMES_H\n#define GLQ_NAMES_H\n\n' + '\n'.join(header) + '\n\n#ifndef GLQ_REAL\n' +
    '\n'.join('#undef %s\n#define %s glq_%s' % (n, n, n) for n in NAMES) + '\n#endif\n\n#endif\n')
