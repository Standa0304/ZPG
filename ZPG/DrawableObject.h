#pragma once

#include "Model.h"
#include "ShaderProgram.h"
#include "Texture.h"
#include "Material.h"
#include "CompositeTransformation.h"

#include <glm/glm.hpp>

class DrawableObject
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    Texture* texture;
    int id;
    glm::mat4 modelMatrix;
    Material material;

    CompositeTransformation* transformation = nullptr;
    const Transformation* parentTransformation = nullptr;


public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, glm::vec3 position, glm::vec3 scale, float rotationY, Texture* texture);

    void draw();
    glm::mat4 getModelMatrix() const;
    int getID() const;
    void setModelMatrix(glm::mat4 matrix);
    void setMaterial(const Material& material);
    void setTransformation(CompositeTransformation* transformation, const Transformation* parentTransformation = nullptr);
};