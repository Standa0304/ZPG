#pragma once

#include "Transformation.h"
#include <glm/gtc/matrix_transform.hpp>

class Scaling : public Transformation
{
private:
    glm::vec3 size;

public:
    Scaling(glm::vec3 size);
    void setSize(glm::vec3 size);
    glm::mat4 getMatrix() const override;
};