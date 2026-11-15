#pragma once

#include "Model.h"
#include "ShaderProgram.h"
#include "Texture.h"

#include <glm/glm.hpp>

class DrawableObject
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    Texture* texture;
    int id;
    glm::mat4 modelMatrix;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, glm::vec3 position, glm::vec3 scale, float rotationY, Texture* texture);

    void draw();
    glm::mat4 getModelMatrix() const;
    int getID() const;
    void setModelMatrix(glm::mat4 matrix);
};