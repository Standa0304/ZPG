#pragma once
#include <glm/vec3.hpp>

class ShaderProgram; 

class Material
{
private:
    glm::vec3 ambient, diffuse, specular;
    float shininess;

public:
    Material(glm::vec3 ambient   = glm::vec3(0.06f),
             glm::vec3 diffuse   = glm::vec3(2.0f),
             glm::vec3 specular  = glm::vec3(0.15f),
             float shininess     = 32.0f);

    void apply(ShaderProgram* shaderProgram) const;

};