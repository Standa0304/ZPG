#pragma once
#include <glm/vec3.hpp>

class ShaderProgram;

class Material
{
private:
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;

public:
    Material(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess);

    void apply(ShaderProgram* shaderProgram) const;
};