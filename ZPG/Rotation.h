#pragma once

#include "Transformation.h"
#include <glm/gtc/matrix_transform.hpp>

class Rotation : public Transformation
{
private:
    float angle;
    glm::vec3 axis;

public:
    Rotation(float angle, glm::vec3 axis);
    void setAngle(float angle);
    glm::mat4 getMatrix() const override;
};