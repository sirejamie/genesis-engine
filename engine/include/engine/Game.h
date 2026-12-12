#ifndef GENESIS_ENGINE_GAME_H_
#define GENESIS_ENGINE_GAME_H_

#include "Input.h"
#include "Renderer.h"

class Game {
  public:
    ~Game() = default;

    virtual void initialize(Renderer& renderer) = 0;
    virtual void update(Input& input, float deltaTime, Vector2<uint> viewportSize) = 0;
    virtual void render(Renderer& renderer) = 0;
};

#endif // GENESIS_ENGINE_GAME_H_