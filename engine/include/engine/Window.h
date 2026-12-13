#ifndef GENESIS_ENGINE_WINDOW_H_
#define GENESIS_ENGINE_WINDOW_H_

#include <string>

#include "engine/types/Common.h"
#include "engine/types/Vector.h"

struct GLFWwindow;
struct GLFWmonitor;

class Window {
  public:
    Window();
    Window(std::string &_title, uint _width, uint _height);
    ~Window();

    GLFWwindow *getHandle() const;

    bool isMinimized() const;

    Vector2<uint> getSize() const;
    uint getWidth() const;
    uint getHeight() const;

    bool shouldClose() const;

    void pollEvents();
    void swapBuffers();

  private:
    GLFWwindow *window;
    GLFWmonitor *monitor;

    std::string title;
    uint width;
    uint height;

    void construct();
    void destruct();
};

#endif // GENESIS_ENGINE_WINDOW_H_