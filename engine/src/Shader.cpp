#include "engine/Shader.h"

#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "glad/gl.h"

#include "engine/util/Logger.h"

namespace fs = std::filesystem;

std::string readFile(const std::string path) {
    std::ifstream file;

    if (!fs::exists(path)) {
        LOG_ERROR(
            "ReadFile: Cannot locate file '%s' because it does not exist",
            path.c_str());
        exit(EXIT_FAILURE);
    }

    if (!fs::is_regular_file(path)) {
        LOG_ERROR("ReadFile: Item at path '%s' is not a file", path.c_str());
        exit(EXIT_FAILURE);
    }

    // ensure ifstream objects can throw exceptions
    file.exceptions(std::ifstream::badbit);

    try {
        file.open(path);

        if (!file.is_open()) {
            LOG_ERROR("ReadFile: File '%s' cannot be opened or permission "
                      "was denied",
                      path.c_str());
            exit(EXIT_FAILURE);
        }

        std::stringstream stream;
        stream << file.rdbuf();
        file.close();

        return stream.str();
    } catch (std::ifstream::failure e) {
        LOG_ERROR("ReadFile: Failed to read file at path '%s' due to: %s",
                  path.c_str(), e.what());
        exit(EXIT_FAILURE);
    }
}

static bool checkShader(GLuint shader, const char *name) {
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok)
        return true;

    GLint length = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    std::vector<char> log(length > 1 ? length : 1);
    glGetShaderInfoLog(shader, (GLsizei)log.size(), nullptr, log.data());
    LOG_ERROR("Shader '%s' failed to compile:\n%s", name, log.data());
    return false;
}

static bool checkProgram(GLuint program) {
    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (ok)
        return true;

    GLint length = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
    std::vector<char> log(length > 1 ? length : 1);
    glGetProgramInfoLog(program, (GLsizei)log.size(), nullptr, log.data());
    LOG_ERROR("Program failed to link:\n%s", log.data());
    return false;
}

// ---

Shader::Shader() {}

Shader::Shader(std::string _vertexFile, std::string _fragmentFile)
    : vertexFile(_vertexFile), fragmentFile(_fragmentFile) { construct(); }

Shader::~Shader() { destruct(); }

// ---

GLuint Shader::getProgram() { return shaderProgram; }

void Shader::useProgram() { glUseProgram(shaderProgram); }

// ---

void Shader::construct() {
        const std::string fragmentSourceString =
        readFile(fragmentFile).c_str();
    const std::string vertexSourceString =
        readFile(vertexFile).c_str();

    const char *fragmentSource = fragmentSourceString.c_str();
    const char *vertexSource = vertexSourceString.c_str();

    int success;
    const int infoLogLength = 2048;
    char infoLog[infoLogLength];

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, nullptr);
    glCompileShader(vertexShader);

    if (!checkShader(vertexShader, "VERTEX"))
        exit(EXIT_FAILURE);

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
    glCompileShader(fragmentShader);

    if (!checkShader(fragmentShader, "FRAGMENT"))
        exit(EXIT_FAILURE);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    if (!checkProgram(shaderProgram))
        exit(EXIT_FAILURE);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::destruct() {
    glDeleteProgram(shaderProgram);
}
