#ifndef GENESIS_ENGINE_RENDERER_H_
#define GENESIS_ENGINE_RENDERER_H_

#include "types/Color.h"
#include "types/Vector.h"
#include "Shader.h"

class Renderer {
  public:
    Renderer();
    ~Renderer();

    void beginFrame();
    void endFrame();
    
    void setBackgroundColor(Color3 color);
    void drawRectangle(Vector2<float> position, Vector2<float> size);

    void setViewportSize(Vector2<uint> newViewportSize);
    Vector2<uint> getViewportSize() const;

  private:
    Shader shader;

    Vector2<uint> viewportSize;
    Color3 backgroundColor;

    uint rectangleVertexArrayObject;

    void construct();
    void destruct();
};

#endif // GENESIS_ENGINE_RENDERER_H_