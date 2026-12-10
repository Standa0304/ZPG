#include "Material.h"
#include "ShaderProgram.h"

Material::Material(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess)
    : ambient(ambient), 
      diffuse(diffuse),
      specular(specular), 
      shininess(shininess)
{
}

void Material::apply(ShaderProgram* sp) const
{
    sp->setUniform("material.ambient", ambient);
    sp->setUniform("material.diffuse", diffuse);
    sp->setUniform("material.specular", specular);
    sp->setUniform("material.shininess", shininess);
}