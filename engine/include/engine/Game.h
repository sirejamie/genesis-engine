#ifndef GENESIS_ENGINE_GAME_H_
#define GENESIS_ENGINE_GAME_H_

class Game {
  public:
    ~Game() = default;

    virtual void initialize() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
};

#endif // GENESIS_ENGINE_GAME_H_