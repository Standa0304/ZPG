
#include "SpheresScene.h"

#include "../models/sphere.h"

SpheresScene::SpheresScene(ResourceManager* resources)
    : BaseScene(resources)
{
}

void SpheresScene::create()
{
    ModelManager& modelManager = *resources->getModelManager();

    ShaderProgram* phongProgram = resources->getShader("phong");

    Model* sphereModel = modelManager.addModel((float*)sphere, sizeof(sphere), 6);

    DrawableObject* sphere1 = scene.addObject(sphereModel, phongProgram, glm::vec3(-1.5f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);

    DrawableObject* sphere2 = scene.addObject(sphereModel, phongProgram, glm::vec3(1.5f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);

    DrawableObject* sphere3 = scene.addObject(sphereModel, phongProgram, glm::vec3(0.0f, 0.0f, -1.5f), glm::vec3(0.5f), 0.0f);

    DrawableObject* sphere4 = scene.addObject(sphereModel, phongProgram, glm::vec3(0.0f, 0.0f, 1.5f), glm::vec3(0.5f), 0.0f);

    Material matte(glm::vec3(0.06f), glm::vec3(1.0f, 0.2f, 0.2f), glm::vec3(0.05f), 8.0f);

    Material plastic(glm::vec3(0.06f), glm::vec3(0.2f, 0.3f, 1.0f), glm::vec3(0.8f), 64.0f);

    Material shiny(glm::vec3(0.06f), glm::vec3(0.2f, 1.0f, 0.3f), glm::vec3(1.0f), 128.0f);

    Material neutral(glm::vec3(0.06f), glm::vec3(0.8f, 0.8f, 0.8f), glm::vec3(0.3f), 32.0f);

    sphere1->setMaterial(matte);
    sphere2->setMaterial(plastic);
    sphere3->setMaterial(shiny);
    sphere4->setMaterial(neutral);
}
