#ifndef GAMES_PONG_H_
#define GAMES_PONG_H_

#include "engine/Game.h"

struct GameState {
    int player1Score = 0; // player1 - left side
    int player2Score = 0; // player2 - right side
};

struct Paddle {
    Vector2<float> position{0.0f, 0.0f};
    Vector2<float> size{0.0f, 0.0f};
};

struct Ball {
    Vector2<float> position{0.0f, 0.0f};
    Vector2<float> size{0.0f, 0.0f};
    Vector2<float> velocity{0.0f, 0.0f};
};

class Pong : public Game {
  public:
    void initialize(Renderer &renderer);
    void update(Input &input, float deltaTime, Vector2<uint> viewportSize);
    void render(Renderer &renderer);

  private:
    GameState game;
    Paddle player1;
    Paddle player2;
    Ball ball;

    float paddleSpeed;
    float ballSpeedMultiplier;

    bool overlaps(Vector2<float> positionA, Vector2<float> positionB, Vector2<float> sizeA,
                  Vector2<float> sizeB) {
        return (std::abs(positionA.x - positionB.x) * 2.0f < (sizeA.x + sizeB.x) &&
                std::abs(positionA.y - positionB.y) * 2.0f < (sizeA.y + sizeB.y));
    }
};

#endif // GAMES_PONG_H_