#include "Scaling.h"

Scaling::Scaling(glm::vec3 size)
{
    this->size = size;
}

glm::mat4 Scaling::getMatrix() const
{
    return glm::scale(glm::mat4(1.0f), size);
}

void Scaling::setSize(glm::vec3 size)
{
    this->size = size;
}