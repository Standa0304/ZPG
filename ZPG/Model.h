#pragma once

#include <cstddef>
#include <vector>
#include <glad/gl.h>
#include <glm/glm.hpp>

class Model{
private:
    GLuint VBO;
    GLuint VAO;
    GLuint instanceVBO;

    size_t vertexCount;
    size_t stride;

    bool instanceAttributesConfigured;
    bool instanceDataUploaded;

public:
    Model(float* vertices, size_t size, size_t stride);
    void draw();

    void drawInstanced(const std::vector<glm::mat4>& matrices);

    ~Model();
};