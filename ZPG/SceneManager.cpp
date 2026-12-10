#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <cstdlib>
#include "SceneManager.h"
#include "CompositeTransformation.h"
#include "Rotation.h"
#include "Translation.h"
#include "Scaling.h"

SceneManager::SceneManager(ResourceManager* resources)
    : resources(resources),
      scene1(resources),
      scene2(resources),
      scene3(resources),
      scene4(resources),
      scene5(resources),
      currentScene(nullptr)
{
}

SceneManager::~SceneManager() = default;

std::vector<DrawableObject*>& SceneManager::getFireflies()
{
    return scene3.getFireflies();
}

std::vector<RandomFirefly>& SceneManager::getRandomFireflies()
{
    return scene3.getRandomFireflies();
}
void SceneManager::setScene(int sceneNumber)
{
    switch (sceneNumber)
    {
        case 1:
            currentScene = scene1.getScene();
            break;

        case 2:
            currentScene = scene2.getScene();
            break;

        case 3:
            currentScene = scene3.getScene();
            break;

        case 4:
            currentScene = scene4.getScene();
            break;

        case 5:
            currentScene = scene5.getScene();
            break;

        default:
            break;
    }
}

Scene* SceneManager::getCurrentScene()
{
    return currentScene;
}

Scene* SceneManager::getScene(int sceneNumber)
{
    switch (sceneNumber)
    {
        case 1: return scene1.getScene();
        case 2: return scene2.getScene();
        case 3: return scene3.getScene();
        case 4: return scene4.getScene();
        case 5: return scene5.getScene();
        default: return nullptr;
    }
}

DrawableObject* SceneManager::getEarthObject()
{
    return scene1.getEarthObject();
}

DrawableObject* SceneManager::getMoonObject()
{
    return scene1.getMoonObject();
}


DrawableObject* SceneManager::getShrekObject()
{
    return scene3.getShrekObject();
}

DrawableObject* SceneManager::getFionaObject()
{
    return scene3.getFionaObject();
}

DrawableObject* SceneManager::getInitialFirefly()
{
    return scene3.getInitialFirefly();
}


void SceneManager::createScenes()
{
    scene1.create();
    scene2.create();
    scene3.create();
    scene4.create();
    scene5.create();

    setScene(1);
}

void SceneManager::update(float deltaTime, float currentTime)
{
    if (currentScene == scene1.getScene())
    {
        scene1.update(deltaTime, currentTime);
    }

    if (currentScene == scene3.getScene())
    {
        scene3.update(deltaTime, currentTime);
    }
}


void SceneManager::beginMovementInput()
{
    scene3.beginMovementInput();
}

bool SceneManager::addMovementPoint(glm::vec3 position)
{
    return scene3.addMovementPoint(position);
}


void SceneManager::beginBezierInput()
{
    scene3.beginBezierInput();
}

bool SceneManager::addBezierPoint(glm::vec3 position)
{
    return scene3.addBezierPoint(position);
}

void SceneManager::beginSplineInput()
{
    scene3.beginSplineInput();
}

bool SceneManager::addSplinePoint(glm::vec3 position)
{
    return scene3.addSplinePoint(position);
}

glm::vec3 SceneManager::getOrbitingLightPosition()
{
    return scene3.getOrbitingLightPosition();
}