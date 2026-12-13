#ifndef GENESIS_ENGINE_ENGINE_H_
#define GENESIS_ENGINE_ENGINE_H_

#include <string>

#include "Game.h"
#include "Input.h"
#include "Renderer.h"
#include "Window.h"
#include "types/Common.h"

class Engine {
  public:
    Engine(std::string &_title, uint _width, uint _height);
    ~Engine() = default;

    void run(Game &game);

  private:
    Window window;
    Renderer renderer;
    Input input;
};

#endif // GENESIS_ENGINE_ENGINE_H_