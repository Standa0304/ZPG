#pragma once

#include "DrawableObject.h"

#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include "Skybox.h"

class Scene
{
private:
    std::vector<DrawableObject*> objects;

    struct InstancedGroup
    {
        Model* model;
        ShaderProgram* shaderProgram;
        Texture* texture;
        std::vector<glm::mat4> matrices;
    };

    std::vector<InstancedGroup> instancedGroups;
public:
    Scene();
    ~Scene();

    DrawableObject*  addObject(Model* model, ShaderProgram* ShaderProgram, glm::vec3 position, glm::vec3 scale, float rotationY, Texture* texture = nullptr);

    void draw();

    Skybox* skybox = nullptr;

    size_t addInstancedGroup(Model* model, ShaderProgram* shaderProgram, Texture* texture);
    void addInstanceToGroup(size_t groupIndex, glm::mat4 matrix);

    void setSkybox(Skybox* skybox);
    Skybox* getSkybox();
    void removeObjectByID(int id);
    void scaleObjectByID(int id);

};