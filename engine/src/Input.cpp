#include "engine/Input.h"

#include "GLFW/glfw3.h"

Input::Input(GLFWwindow *_window)
    : window(_window), keyMapping({{Key::W, GLFW_KEY_W},
                                   {Key::S, GLFW_KEY_S},
                                   {Key::A, GLFW_KEY_A},
                                   {Key::D, GLFW_KEY_D},

                                   {Key::UP, GLFW_KEY_UP},
                                   {Key::DOWN, GLFW_KEY_DOWN},
                                   {Key::LEFT, GLFW_KEY_LEFT},
                                   {Key::RIGHT, GLFW_KEY_RIGHT}}) {}

// ---

bool Input::isKeyDown(Key key) const {
    return glfwGetKey(window, keyMapping.find(key)->second) == GLFW_PRESS;
}