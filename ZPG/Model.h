#pragma once
#include <cstddef>
#include <glad/gl.h>

class Model{
private:
    GLuint VBO;
    GLuint VAO;
    GLuint instanceVBO;

    size_t vertexCount;
    size_t stride;

    bool instanceAttributesConfigured;

public:
    Model(float* vertices, size_t size, size_t stride);
    void draw();

    void drawInstanced(const std::vector<glm::mat4>& matrices);

    ~Model();
};