#include "engine/Engine.h"

#include <string>

#include "GLFW/glfw3.h"
#include "engine/Game.h"
#include "engine/Window.h"
#include "engine/types/Common.h"

Engine::Engine(std::string& _title, uint _width, uint _height) 
    : window(_title, _width, _height) {}

// ---

void Engine::run(Game &game) {
    game.initialize(renderer);

    float lastTime = 0.0;

    while (!window.shouldClose()) {
        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        window.pollEvents();

        if (!window.isMinimized())
            renderer.setViewportSize(window.getSize());

        Vector2<uint> viewportSize = renderer.getViewportSize();
        game.update(deltaTime, viewportSize);

        renderer.beginFrame();
        game.render(renderer);
        renderer.endFrame();

        window.swapBuffers();
    }
}