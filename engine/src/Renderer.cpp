#include "engine/Renderer.h"

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "glad/gl.h"

#include "engine/types/Color.h"
#include "engine/Shader.h"

Renderer::Renderer()
    : shader("./shaders/vertex.glsl", "./shaders/fragment.glsl") { construct(); }

Renderer::~Renderer() { destruct(); }

// ---

void Renderer::beginFrame() {
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(backgroundColor.r / 255.0f, backgroundColor.g / 255.0f, backgroundColor.b / 255.0f, 1.0f);

    shader.useProgram();

        // projection
    glm::mat4 projection = glm::ortho(0.0f, (float)viewportSize.x,
                                      (float)viewportSize.y, 0.0f, -1.0f, 1.0f);

    GLint projectionLocation =
        glGetUniformLocation(shader.getProgram(), "projection");
    glUniformMatrix4fv(projectionLocation, 1, GL_FALSE,
                       glm::value_ptr(projection));

    // view
    glm::mat4 view = glm::mat4(1.0f);

    GLint viewLocation = glGetUniformLocation(shader.getProgram(), "view");
    glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(view));
}

void Renderer::endFrame() {
    glBindVertexArray(0);
}

void Renderer::setBackgroundColor(Color3 color) {
    backgroundColor = color;
}
    
void Renderer::drawRectangle(Vector2<float> position, Vector2<float> size) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position.x, position.y, 0.0f));
    model = glm::scale(model, glm::vec3(size.x, size.y, 1.0f));

    GLint modelLocation = glGetUniformLocation(shader.getProgram(), "model");
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));

    // --

    glBindVertexArray(rectangleVertexArrayObject);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void Renderer::setViewportSize(Vector2<uint> size) { 
    viewportSize = size;
    glViewport(0, 0, size.x, size.y); 
}

Vector2<uint> Renderer::getViewportSize() const { return viewportSize; }

// ---

void Renderer::construct() {
    // clang-format off
    
    float rectangleVertices[] = {
        // x, y, z | r, g, b

        -0.5f, 0.5f, 0.0f,      1.0f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.0f,       0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,     0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.0f,      1.0f, 1.0f, 1.0f,
    };

    int rectangleIndices[] = {
        0, 1, 2, 
        1, 2, 3,
    };

    // clang-format on

    glGenVertexArrays(1, &rectangleVertexArrayObject);
    glBindVertexArray(rectangleVertexArrayObject);

    GLuint vertexBufferObject;
    glGenBuffers(1, &vertexBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
    glBufferData(GL_ARRAY_BUFFER, sizeof(rectangleVertices), rectangleVertices,
                 GL_STATIC_DRAW);

    GLuint elementBufferObject;
    glGenBuffers(1, &elementBufferObject);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(rectangleIndices),
                 rectangleIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, (6 * sizeof(float)), 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, (6 * sizeof(float)), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Renderer::destruct() {
    glDeleteVertexArrays(1, &rectangleVertexArrayObject);
}
