#ifndef GAMES_PONG_H_
#define GAMES_PONG_H_

#include "engine/Game.h"

struct GameState {
    int player1Score; // player1 - left side
    int player2Score; // player2 - right side
};

struct Paddle {
    Vector2<float> position;
    Vector2<float> size;
};

struct Ball {
    Vector2<float> position;
    Vector2<float> size;
    Vector2<float> velocity;
};

class Pong : public Game {
  public:
    void initialize(Renderer &renderer);
    void update(Input& input, float deltaTime, Vector2<uint> viewportSize);
    void render(Renderer &renderer); 

  private:
    Paddle player1;
    Paddle player2;
    Ball ball;

    float paddleSpeed;
};

#endif // GAMES_PONG_H_