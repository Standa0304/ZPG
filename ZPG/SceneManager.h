#pragma once

#include "Scene.h"
#include "ResourceManager.h"
#include "Skybox.h"
#include <vector>
#include "Scenes/SpheresScene.h"
#include "Scenes/SolarSystemScene.h"
#include "Scenes/ForestScene.h"
#include "Scenes/LoginScene.h"
#include "Scenes/ClassroomScene.h"

class SceneManager
{
private:
    ResourceManager* resources;

    SolarSystemScene scene1;
    SpheresScene scene2;
    ForestScene scene3;
    LoginScene scene4;
    ClassroomScene scene5;

    Scene* currentScene;

public:
    SceneManager(ResourceManager* resources);
    ~SceneManager();

    void createScenes();

    void setScene(int sceneNumber);
    Scene* getCurrentScene();
    Scene* getScene(int sceneNumber);

    DrawableObject* getEarthObject();
    DrawableObject* getMoonObject();
    DrawableObject* getShrekObject();
    DrawableObject* getFionaObject();
    DrawableObject* getInitialFirefly();

    void update(float deltaTime, float currentTime);

    std::vector<DrawableObject*>& getFireflies();
    std::vector<RandomFirefly>& getRandomFireflies();

    glm::vec3 getOrbitingLightPosition();

    void beginMovementInput();
    bool addMovementPoint(glm::vec3 position);

    void beginBezierInput();
    bool addBezierPoint(glm::vec3 position);

    void beginSplineInput();
    bool addSplinePoint(glm::vec3 position);

    void createMovingFirefly();
};