#ifndef ENGINE_UTIL_DEBUGGER_H_
#define ENGINE_UTIL_DEBUGGER_H_

#include "glad/gl.h"

#include "Logger.h"

static void checkGL(const char *file, int line) {
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) {
        const char *name = "UNKNOWN";
        switch (err) {
        case GL_INVALID_ENUM:
            name = "GL_INVALID_ENUM";
            break;
        case GL_INVALID_VALUE:
            name = "GL_INVALID_VALUE";
            break;
        case GL_INVALID_OPERATION:
            name = "GL_INVALID_OPERATION";
            break;
        case GL_OUT_OF_MEMORY:
            name = "GL_OUT_OF_MEMORY";
            break;
        case GL_INVALID_FRAMEBUFFER_OPERATION:
            name = "GL_INVALID_FRAMEBUFFER_OPERATION";
            break;
        }
        LOG_ERROR("OpenGL error %s (0x%x) at line %d in file %s", name, err,
                  line, file);
    }
}

#ifndef NDEBUG
#define GL_CHECK() checkGL(__FILE__, __LINE__)
#else
#define GL_CHECK() ((void)0)
#endif

#endif // ENGINE_UTIL_DEBUGGER_H_