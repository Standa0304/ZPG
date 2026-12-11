#include "LoginScene.h"

#include "../models/login.h"

LoginScene::LoginScene(ResourceManager* resources)
    : BaseScene(resources)
{
}

void LoginScene::create()
{
    ModelManager& modelManager = *resources->getModelManager();

    ShaderProgram* normalProgram = resources->getShader("normal");

    Model* loginModel = modelManager.addModel((float*)loginVertices, sizeof(loginVertices), 6);

    scene.addObject(loginModel, normalProgram, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.6f);
}
