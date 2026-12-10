#pragma once

#include "Transformation.h"
#include <glm/gtc/matrix_transform.hpp>

class Translation : public Transformation
{
private:
    glm::vec3 position;

public:
    Translation(glm::vec3 position);
    void setPosition(glm::vec3 position);
    glm::mat4 getMatrix() const override;
};