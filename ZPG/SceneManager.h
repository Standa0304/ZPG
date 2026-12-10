#pragma once

#include "Scene.h"
#include "ResourceManager.h"
#include "Skybox.h"
#include <vector>
#include "CompositeTransformation.h"
#include "Rotation.h"
#include <array>

struct RandomFirefly
{
    DrawableObject* object;
    glm::vec3 position;
    glm::vec3 direction;
    float speed;
    float changeTimer;
};

class SceneManager
{
private:
    ResourceManager* resources;

    CompositeTransformation earthOrbitTransform;
    CompositeTransformation earthLocalTransform;
    CompositeTransformation moonLocalTransform;

    Rotation* earthOrbitRotation = nullptr;
    Rotation* earthSelfRotation = nullptr;
    Rotation* moonOrbitRotation = nullptr;

    Scene scene1;
    Scene scene2;
    Scene scene3;
    Scene scene4;
    Scene scene5;

    Scene* currentScene;
    Skybox* skybox;

    DrawableObject* earthObject;
    DrawableObject* moonObject;
    DrawableObject* shrekObject;
    DrawableObject* fionaObject;
    DrawableObject* initialFirefly;

    std::vector<DrawableObject*> fireflies;
    std::vector<RandomFirefly> randomFireflies;

    glm::vec3 orbitingLightPosition;

    glm::vec3 pointA;
    glm::vec3 pointB;
    int movementPointCount;
    float movementStartTime;
    bool movementStarted;

    std::array<glm::vec3, 4> bezierPoints;
    int bezierPointCount;
    float bezierStartTime;
    bool bezierMovementStarted;

    std::array<glm::vec3, 7> splinePoints;
    int splinePointCount;
    float splineStartTime;
    bool splineMovementStarted;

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