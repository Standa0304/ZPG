#include "Scene.h"

Scene::Scene()
{
}

Scene::~Scene()
{
    for (DrawableObject* object : objects)
    {
        delete object;
    }

}

DrawableObject* Scene::addObject(Model* model, ShaderProgram* shaderProgram, glm::vec3 position, glm::vec3 scale, float rotationY, Texture* texture)
{
    DrawableObject* object = new DrawableObject(model, shaderProgram, position, scale, rotationY, texture);

    objects.push_back(object);

    return object;
}

void Scene::draw()
{
    if (skybox != nullptr)
    {
        skybox->draw();
    }
    
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    for (DrawableObject* object : objects)
    {
        glStencilFunc(GL_ALWAYS, object->getID(), 0xFF);
        object->draw();
    }

    for (InstancedGroup& group : instancedGroups)
    {
        group.shaderProgram->use();

        if (group.texture != nullptr)
        {
            group.texture->bind(0);
            group.shaderProgram->setUniform("textureUnitID", 0);
        }

        group.shaderProgram->setUniform("useInstancing", true);
        group.shaderProgram->setUniform("modelMatrix", glm::mat4(1.0f));

        glStencilMask(0x00);

        group.model->drawInstanced(group.matrices);

        glStencilMask(0xFF);
    }
}

void Scene::setSkybox(Skybox* skybox)
{
    this->skybox = skybox;
}

Skybox* Scene::getSkybox()
{
    return skybox;
}

void Scene::removeObjectByID(int id)
{
    for (int i = 0; i < objects.size(); i++)
    {
        if (objects[i]->getID() == id)
        {
            delete objects[i];

            objects.erase(objects.begin() + i);

            std::cout << "Removed" << std::endl;

            return;
        }
    }
}

void Scene::scaleObjectByID(int id)
{
    for (int i = 0; i < objects.size(); i++)
    {
        if (objects[i]->getID() == id)
        {
            glm::mat4 matrix = objects[i]->getModelMatrix();

            matrix = glm::scale(matrix, glm::vec3(1.1f));

            objects[i]->setModelMatrix(matrix);

            return;
        }
    }
}

size_t Scene::addInstancedGroup(Model* model, ShaderProgram* shaderProgram, Texture* texture)
{
    InstancedGroup group;

    group.model = model;
    group.shaderProgram = shaderProgram;
    group.texture = texture;

    instancedGroups.push_back(group);

    return instancedGroups.size() - 1;
}

void Scene::addInstanceToGroup(size_t groupIndex, glm::mat4 matrix)
{
    if (groupIndex >= instancedGroups.size())
    {
        return;
    }

    instancedGroups[groupIndex].matrices.push_back(matrix);
}