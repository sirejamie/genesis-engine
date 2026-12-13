#include "Pong.h"
#include "engine/Engine.h"

int main(int charc, char **argv) {
    std::string title = "Hello, Pong!";
    int width = 640;
    int height = 640;

    // --

    Pong pong;
    Engine engine(title, width, height);

    engine.run(pong);
    return 0;
}