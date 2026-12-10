#include "Translation.h"

Translation::Translation(glm::vec3 position)
{
    this->position = position;
}

glm::mat4 Translation::getMatrix() const
{
    return glm::translate(glm::mat4(1.0f), position);
}

void Translation::setPosition(glm::vec3 position)
{
    this->position = position;
}