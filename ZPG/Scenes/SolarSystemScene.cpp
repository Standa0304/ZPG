#include "SolarSystemScene.h"
#include "../models/sun.h"
#include "../models/earth.h"
#include "../models/moon.h"
#include "../models/rocket.h"
#include "../Translation.h"
#include "../Scaling.h"

SolarSystemScene::SolarSystemScene(ResourceManager* resources)
    : BaseScene(resources)
{
}

void SolarSystemScene::create()
{
    ModelManager& modelManager = *resources->getModelManager();

    ShaderProgram* normalProgram = resources->getShader("normal");
    ShaderProgram* phongProgram = resources->getShader("phong");
    ShaderProgram* lambertProgram = resources->getShader("lambert");

    Model* sunModel = modelManager.addModel((float*)sun, sizeof(sun), 9);

    Model* earthModel = modelManager.addModel((float*)earth, sizeof(earth), 9);

    Model* moonModel = modelManager.addModel((float*)moon, sizeof(moon), 9);

    Model* rocketModel = modelManager.addModel((float*)rocket, sizeof(rocket), 9);

    earthOrbitTransform.addTransformation(earthOrbitRotation = new Rotation(0.0f, glm::vec3(0, 1, 0)));

    earthOrbitTransform.addTransformation(new Translation(glm::vec3(4.0f, 0.0f, 0.0f)));

    earthLocalTransform.addTransformation(earthSelfRotation = new Rotation(0.0f, glm::vec3(0, 1, 0)));

    earthLocalTransform.addTransformation(new Scaling(glm::vec3(0.4f)));

    moonLocalTransform.addTransformation(moonOrbitRotation = new Rotation(0.0f, glm::vec3(0, 1, 0)));

    moonLocalTransform.addTransformation(new Translation(glm::vec3(0.5f, 0.0f, 0.0f)));

    moonLocalTransform.addTransformation(new Scaling(glm::vec3(0.1f)));

    earthObject = scene.addObject(earthModel, phongProgram, glm::vec3(2.5f, 0.0f, 0.0f), glm::vec3(0.2f), 0.0f);

    moonObject = scene.addObject(moonModel, phongProgram, glm::vec3(3.0f, 0.0f, 0.0f), glm::vec3(0.05f), 0.0f);

    earthObject->setTransformation(&earthLocalTransform, &earthOrbitTransform);

    moonObject->setTransformation(&moonLocalTransform, &earthOrbitTransform);

    scene.addObject(sunModel, normalProgram, glm::vec3(0.0f), glm::vec3(0.5f), 0.0f);

    scene.addObject(rocketModel, lambertProgram, glm::vec3(3.2f, 0.0f, 0.0f), glm::vec3(0.1f), glm::radians(70.0f));
}

void SolarSystemScene::update(float deltaTime, float currentTime)
{
    earthOrbitRotation->setAngle(currentTime * 1.0f);

    earthSelfRotation->setAngle(currentTime * 0.2f);

    moonOrbitRotation->setAngle(currentTime * 0.2f);
}

DrawableObject* SolarSystemScene::getEarthObject()
{
    return earthObject;
}

DrawableObject* SolarSystemScene::getMoonObject()
{
    return moonObject;
}
