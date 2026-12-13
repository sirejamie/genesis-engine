#include "Pong.h"

#include <algorithm>
#include <iostream>

#include "engine/types/Vector.h"

void Pong::initialize(Renderer &renderer) {
    renderer.setBackgroundColor({25, 25, 25});

    // --

    paddleSpeed = 150.0f;
    ballSpeedMultiplier = 3.0f;

    // --

    Vector2<uint> viewportSize = renderer.getViewportSize();
    Vector2<float> halfViewportSize{viewportSize.x / 2.0f, viewportSize.y / 2.0f};

    player1.position =
        Vector2<float>{halfViewportSize.x - (halfViewportSize.x - 20.0f), halfViewportSize.y};
    player1.size = Vector2<float>{10.0f, 100.0f};

    player2.position = Vector2<float>{(viewportSize.x - 20.0f), halfViewportSize.y};
    player2.size = Vector2<float>{10.0f, 100.0f};

    ball.position = Vector2<float>{halfViewportSize.x, halfViewportSize.y};
    ball.size = Vector2<float>{10.0f, 10.0f};
    ball.velocity = Vector2<float>{100.0f, 100.0f};
}

void Pong::update(Input &input, float deltaTime, Vector2<uint> viewportSize) {
    Vector2<float> halfViewportSize{viewportSize.x / 2.0f, viewportSize.y / 2.0f};

    ball.position += ball.velocity * deltaTime;

    if (input.isKeyDown(Key::W))
        player1.position.y -= paddleSpeed * deltaTime;

    if (input.isKeyDown(Key::S))
        player1.position.y += paddleSpeed * deltaTime;

    if (input.isKeyDown(Key::UP))
        player2.position.y -= paddleSpeed * deltaTime;

    if (input.isKeyDown(Key::DOWN))
        player2.position.y += paddleSpeed * deltaTime;

    player1.position.y = std::clamp(player1.position.y, player1.size.y / 2.0f,
                                    viewportSize.y - (player1.size.y / 2.0f));

    player2.position.y = std::clamp(player2.position.y, player2.size.y / 2.0f,
                                    viewportSize.y - (player2.size.y / 2.0f));

    // --

    float halfBallHeight = ball.size.y / 2.0f;

    if (overlaps(ball.position, player1.position, ball.size, player1.size)) {
        if (ball.velocity.x < 0.0) {
            ball.position.x = player1.position.x + player1.size.x / 2.0f + halfBallHeight;
            ball.velocity.x = -ball.velocity.x;
        }
    }

    if (overlaps(ball.position, player2.position, ball.size, player2.size)) {
        if (ball.velocity.x > 0.0) {
            ball.position.x = player2.position.x - player2.size.x / 2.0f - halfBallHeight;
            ball.velocity.x = -ball.velocity.x;
        }
    }

    if (ball.position.y - halfBallHeight <= 0.0f) {
        ball.position.y = halfBallHeight;
        ball.velocity.y = -ball.velocity.y;
    } else if (ball.position.y + halfBallHeight >= viewportSize.y) {
        ball.position.y = viewportSize.y - halfBallHeight;
        ball.velocity.y = -ball.velocity.y;
    }

    if ((ball.position.x + (ball.size.x / 2.0f)) >= viewportSize.x) {
        // right edge

        game.player1Score += 1;
        std::cout << "[Score] Player1 (left) scored 1 point! Total: " << game.player1Score
                  << std::endl;

        ball.position = Vector2<float>{halfViewportSize.x, halfViewportSize.y};
        ball.velocity = Vector2<float>{50.0f, 50.0f} * ballSpeedMultiplier; // speed it up a little
        ball.velocity.x = -ball.velocity.x;                 // invert so ball goes to player1 winner
    } else if ((ball.position.x - (ball.size.x / 2.0f)) <= 0.0f) {
        // left edge

        game.player2Score += 1;
        std::cout << "[Score] Player2 (right) scored 1 point! Total: " << game.player2Score
                  << std::endl;

        ball.position = Vector2<float>{halfViewportSize.x, halfViewportSize.y};
        ball.velocity = Vector2<float>{50.0f, 50.0f} * ballSpeedMultiplier; // speed it up a little
    }
}

void Pong::render(Renderer &renderer) {
    renderer.drawRectangle(player1.position, player1.size);
    renderer.drawRectangle(player2.position, player2.size);
    renderer.drawRectangle(ball.position, ball.size);
}
