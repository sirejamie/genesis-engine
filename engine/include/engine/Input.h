#ifndef GENESIS_ENGINE_INPUT_H_
#define GENESIS_ENGINE_INPUT_H_

#include <unordered_map>

struct GLFWwindow;

enum class Key {
    W,
    S,
    A,
    D,

    UP,
    DOWN,
    LEFT,
    RIGHT,
};

class Input {
  public:
    Input(GLFWwindow* _window);

    bool isKeyDown(Key key) const;

  private:
    GLFWwindow* window;

    std::unordered_map<Key, int> keyMapping;
};

#endif // GENESIS_ENGINE_INPUT_H_