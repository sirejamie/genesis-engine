#ifndef GENESIS_ENGINE_SHADER_H_
#define GENESIS_ENGINE_SHADER_H_

#include <string>

#include "engine/types/Common.h"

class Shader {
  public:
    Shader();
    Shader(std::string _vertexFile, std::string _fragmentFile);
    ~Shader();

    uint getProgram();
    void useProgram();

  private:
    uint shaderProgram;

    std::string vertexFile;
    std::string fragmentFile;

    void construct();
    void destruct();
};

#endif // GENESIS_ENGINE_SHADER_H_