#include "engine/Engine.h"

#include <string>

#include "engine/Game.h"
#include "engine/Window.h"
#include "engine/types/Common.h"

Engine::Engine(std::string& _title, uint _width, uint _height) 
    : window(_title, _width, _height) {}

// ---

void Engine::run(Game &game) {
    game.initialize();

    while (!window.shouldClose()) {
        window.pollEvents();
        window.swapBuffers();
    }
}