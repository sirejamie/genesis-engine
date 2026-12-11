#include "Pong.h"

void Pong::initialize(Renderer& renderer) {
    renderer.setBackgroundColor({ 25, 25, 25 });
}

void Pong::update(float deltaTime, Vector2<uint> viewportSize) {}

void Pong::render(Renderer& renderer) {
    renderer.drawRectangle({ 320.0f, 320.0f }, { 100.0f, 100.0f });
}
