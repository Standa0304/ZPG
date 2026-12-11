#pragma once

#include "BaseScene.h"
#include "../Skybox.h"

#include <vector>
#include <array>

struct RandomFirefly
{
    DrawableObject* object;
    glm::vec3 position;
    glm::vec3 direction;
    float speed;
    float changeTimer;
};

class ForestScene : public BaseScene
{
private:
    Skybox* skybox = nullptr;

    DrawableObject* shrekObject = nullptr;
    DrawableObject* fionaObject = nullptr;
    DrawableObject* initialFirefly = nullptr;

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

    void createMovingFirefly();

public:
    ForestScene(ResourceManager* resources);
    ~ForestScene() override;

    void create() override;
    void update(float deltaTime, float currentTime) override;

    DrawableObject* getShrekObject();
    DrawableObject* getFionaObject();
    DrawableObject* getInitialFirefly();

    std::vector<DrawableObject*>& getFireflies();
    std::vector<RandomFirefly>& getRandomFireflies();

    glm::vec3 getOrbitingLightPosition();

    void beginMovementInput();
    bool addMovementPoint(glm::vec3 position);

    void beginBezierInput();
    bool addBezierPoint(glm::vec3 position);

    void beginSplineInput();
    bool addSplinePoint(glm::vec3 position);
};
