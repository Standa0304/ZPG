#include "Rotation.h"

Rotation::Rotation(float angle, glm::vec3 axis)
{
    this->angle = angle;
    this->axis = axis;
}

glm::mat4 Rotation::getMatrix() const
{
    return glm::rotate(glm::mat4(1.0f), angle, axis);
}

void Rotation::setAngle(float angle)
{
    this->angle = angle;
}