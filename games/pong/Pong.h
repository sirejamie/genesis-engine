#ifndef GAMES_PONG_H_
#define GAMES_PONG_H_

#include "engine/Game.h"

class Pong : public Game {
  public:
    void initialize(Renderer& renderer);
    void update(float deltaTime, Vector2<uint> viewportSize);
    void render(Renderer& renderer);
};

#endif // GAMES_PONG_H_