#ifndef GAMES_PONG_H_
#define GAMES_PONG_H_

#include "engine/Game.h"

class Pong : public Game {
  public:
    void initialize();
    void update(float deltaTime);
    void render();
};

#endif // GAMES_PONG_H_