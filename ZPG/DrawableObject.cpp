#include "DrawableObject.h"

#include <glm/gtc/matrix_transform.hpp>
static int nextID = 1;

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram,glm::vec3 position, glm::vec3 scale, float rotationY, Texture* texture)
{
    id = nextID++;
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->texture = texture;

    modelMatrix = glm::mat4(1.0f);

    modelMatrix = glm::translate(modelMatrix, position);

    modelMatrix = glm::rotate(modelMatrix, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));

    modelMatrix = glm::scale(modelMatrix, scale);
}

void DrawableObject::draw()
{
    shaderProgram->use();

    material.apply(shaderProgram);

    if (texture != nullptr)
    {
        texture->bind(0);
        shaderProgram->setUniform("textureUnitID", 0);
    }

    shaderProgram->setUniform("useInstancing", false);
    shaderProgram->setUniform("modelMatrix", getModelMatrix());

    model->draw();
}


void DrawableObject::setModelMatrix(glm::mat4 matrix)
{
    modelMatrix = matrix;

    transformation = nullptr;
    parentTransformation = nullptr;
}

int DrawableObject::getID() const
{
    return id;
}

glm::mat4 DrawableObject::getModelMatrix() const
{
    if (transformation != nullptr)
    {
        glm::mat4 matrix = transformation->getMatrix();

        if (parentTransformation != nullptr)
        {
            matrix = parentTransformation->getMatrix() * matrix;
        }

        return matrix;
    }

    return modelMatrix;
}

void DrawableObject::setMaterial(const Material& material)
{
    this->material = material;
}

void DrawableObject::setTransformation(CompositeTransformation* transformation, const Transformation* parentTransformation)
{
    this->transformation = transformation;
    this->parentTransformation = parentTransformation;
}