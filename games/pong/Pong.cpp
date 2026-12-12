#include "Pong.h"

#include <algorithm>

#include "engine/types/Vector.h"

void Pong::initialize(Renderer &renderer) {
    renderer.setBackgroundColor({25, 25, 25});

    paddleSpeed = 75.0f;

    Vector2<uint> viewportSize = renderer.getViewportSize();
    Vector2<float> halfViewportSize{viewportSize.x / 2.0f,
                                    viewportSize.y / 2.0f};

    player1.position = Vector2<float>{
        halfViewportSize.x - (halfViewportSize.x - 20.0f), halfViewportSize.y};
    player1.size = Vector2<float>{10.0f, 100.0f};

    player2.position =
        Vector2<float>{(viewportSize.x - 20.0f), halfViewportSize.y};
    player2.size = Vector2<float>{10.0f, 100.0f};

    ball.position = Vector2<float>{halfViewportSize.x, halfViewportSize.y};
    ball.size = Vector2<float>{10.0f, 10.0f};
    ball.velocity = Vector2<float>{50.0f, 50.0f};
}

void Pong::update(Input &input, float deltaTime, Vector2<uint> viewportSize) {
    ball.position += ball.velocity * deltaTime;

    if (input.isKeyDown(Key::W))
        player1.position.y -= paddleSpeed * deltaTime;

    if (input.isKeyDown(Key::S))
        player1.position.y += paddleSpeed * deltaTime;

    if (input.isKeyDown(Key::UP))
        player2.position.y -= paddleSpeed * deltaTime;

    if (input.isKeyDown(Key::DOWN))
        player2.position.y += paddleSpeed * deltaTime;

    player1.position.y =
        std::clamp(player1.position.y, player1.size.y / 2.0f,
                   viewportSize.y - (player1.size.y / 2.0f));

    player2.position.y =
        std::clamp(player2.position.y, player2.size.y / 2.0f,
                   viewportSize.y - (player2.size.y / 2.0f));
}

void Pong::render(Renderer &renderer) {
    renderer.drawRectangle(player1.position, player1.size);
    renderer.drawRectangle(player2.position, player2.size);
    renderer.drawRectangle(ball.position, ball.size);
}
