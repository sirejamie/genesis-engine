#include "engine/Window.h"

#include <string>

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include "glad/gl.h"

#include "engine/types/Common.h"
#include "engine/types/Vector.h"
#include "engine/util/Logger.h"

Window::Window() {}

Window::Window(std::string& _title, uint _width, uint _height)
    : title(_title), width(_width), height(_height), window(nullptr),
      monitor(nullptr) {
    construct();
}

Window::~Window() { destruct(); }

// ---

GLFWwindow* Window::getHandle() const { return window; }

bool Window::isMinimized() const { return (width == 0 || height == 0); }

Vector2<uint> Window::getSize() const { return { width, height }; }

uint Window::getWidth() const { return width; };

uint Window::getHeight() const { return height; };

bool Window::shouldClose() const { return glfwWindowShouldClose(window); }

void Window::pollEvents() { glfwPollEvents(); }
void Window::swapBuffers() { glfwSwapBuffers(window); }

// ---

void Window::construct() {
    glfwSetErrorCallback([](int code, const char *description) {
        LOG_ERROR("GLFW error (code %d): %s", code, description);
    });

    if (!glfwInit()) {
        LOG_ERROR("GLFW was not initialized...");
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    LOG_INFO("Loaded GLFW %s.", glfwGetVersionString());

    window = glfwCreateWindow(width, height, title.c_str(), monitor, nullptr);

    if (!window) {
        LOG_ERROR("GLFW could not create the primary window...");
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    const int gladVersion = gladLoadGL(glfwGetProcAddress);

    if (gladVersion == 0) {
        LOG_ERROR("GLAD and OpenGL failed to initialize...");
        glfwDestroyWindow(window);
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    LOG_INFO("Loaded OpenGL %i.%i", GLAD_VERSION_MAJOR(gladVersion),
             GLAD_VERSION_MINOR(gladVersion));
    LOG_INFO("OpenGL version supported - %s.", glGetString(GL_VERSION));
    LOG_INFO("Graphics Renderer - %s.", glGetString(GL_RENDERER));

    /* 
    int framebufferWidth;
    int framebufferHeight;

    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    */

    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, [](GLFWwindow *window,
                                              int newFramebufferWidth,
                                              int newFramebufferHeight) {
        auto *self = static_cast<Window *>(glfwGetWindowUserPointer(window));
        self->width = newFramebufferWidth;
        self->height = newFramebufferHeight;
    });

    glfwSetKeyCallback(window, [](GLFWwindow *window, int key, int scancode,
                                  int action, int mods) {
        if (action == GLFW_PRESS)
            if (key == GLFW_KEY_ESCAPE)
                glfwSetWindowShouldClose(window, true);
    });
}

void Window::destruct() {
    glfwDestroyWindow(window);
    glfwTerminate();
}