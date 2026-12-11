
#include "ForestScene.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <cstdlib>

#include "../models/sphere.h"
#include "../models/tree.h"
#include "../models/bushes.h"
#include "../models/candle.h"
#include "../models/plain.h"
#include "../models/clock.h"
#include "../models/shrek/shrek.h"
#include "../models/shrek/fiona.h"

static glm::vec3 calculateBezier(const std::array<glm::vec3, 4>& points, float t)
{
    float oneMinusT = 1.0f - t;

    return
        oneMinusT * oneMinusT * oneMinusT * points[0] +
        3.0f * oneMinusT * oneMinusT * t * points[1] +
        3.0f * oneMinusT * t * t * points[2] +
        t * t * t * points[3];
}

static glm::vec3 calculateBezierSpline(const std::array<glm::vec3, 7>& points, float t)
{
    if (t <= 0.5f)
    {
        float localT = t * 2.0f;

        std::array<glm::vec3, 4> firstSegment = {points[0], points[1], points[2], points[3]};

        return calculateBezier(firstSegment, localT);
    }
    else
    {
        float localT = (t - 0.5f) * 2.0f;

        std::array<glm::vec3, 4> secondSegment = {points[3], points[4], points[5], points[6]};

        return calculateBezier(secondSegment, localT);
    }
}

ForestScene::ForestScene(ResourceManager* resources)
    : BaseScene(resources),
      orbitingLightPosition(0.0f),
      pointA(0.0f),
      pointB(0.0f),
      movementPointCount(0),
      movementStartTime(0.0f),
      movementStarted(false),
      bezierPointCount(0),
      bezierStartTime(0.0f),
      bezierMovementStarted(false),
      splinePointCount(0),
      splineStartTime(0.0f),
      splineMovementStarted(false)
{
}

ForestScene::~ForestScene()
{
    delete skybox;
}


void ForestScene::create()
{
    ModelManager& modelManager = *resources->getModelManager();

    ShaderProgram* blueProgram = resources->getShader("blue");
    ShaderProgram* multiphongProgram = resources->getShader("multiphong");
    ShaderProgram* kouleProgram = resources->getShader("koule");
    ShaderProgram* textureProgram = resources->getShader("texture");
    ShaderProgram* skyboxProgram = resources->getShader("skybox");

    Model* plainModel = modelManager.addModel((float*)plain, sizeof(plain), 8);

    Model* clockObjectModel = modelManager.addModel((float*)clockModel, sizeof(clockModel), 9);

    Model* sphereModel = modelManager.addModel((float*)sphere, sizeof(sphere), 6);

    Model* treeModel = modelManager.addModel((float*)tree, sizeof(tree), 8);

    Model* candleModel = modelManager.addModel((float*)candle, sizeof(candle), 8);

    Model* bushModel = modelManager.addModel((float*)bushes, sizeof(bushes), 9);

    Model* shrekModel = modelManager.addModel((float*)shrek, sizeof(shrek), 8);

    Model* fionaModel = modelManager.addModel((float*)fiona, sizeof(fiona), 8);

    Texture* plainTexture = new Texture("models/plain.png");
    Texture* candleTexture = new Texture("models/candle.jpg");
    Texture* treeTexture = new Texture("models/tree.png");

    Texture* shrekTexture = new Texture("models/shrek/shrek.png");
    Texture* fionaTexture = new Texture("models/shrek/fiona.png");

    scene.addObject(candleModel, textureProgram, glm::vec3(10.0f, 0.0f, -8.0f), glm::vec3(2.0f), 0.0f, candleTexture);

    size_t treeGroup = scene.addInstancedGroup(treeModel, textureProgram, treeTexture);

    for (int i = 0; i < 120; i++)
    {
        int randomX = -5000 + rand() % 10001;
        int randomZ = -5000 + rand() % 10001;
        int randomScale = 10 + rand() % 31;

        float randX = randomX / 100.0f;
        float randZ = randomZ / 100.0f;
        float randScale = randomScale / 100.0f;

        glm::mat4 matrix(1.0f);

        matrix = glm::translate(matrix, glm::vec3(randX, 0.0f, randZ));

        matrix = glm::scale(matrix, glm::vec3(randScale));

        scene.addInstanceToGroup(treeGroup, matrix);
    }

    for (int i = 0; i < 80; i++)
    {
        int randomX = -1500 + rand() % 3001;
        int randomZ = -1500 + rand() % 3001;
        int randomScale = 100 + rand() % 81;

        float randX = randomX / 100.0f;
        float randZ = randomZ / 100.0f;
        float randScale = randomScale / 100.0f;

        scene.addObject(bushModel, multiphongProgram, glm::vec3(randX, 0.0f, randZ), glm::vec3(randScale), 0.0f);
    }

    initialFirefly = scene.addObject(sphereModel, kouleProgram, glm::vec3(0.0f, 1.7f, 0.0f), glm::vec3(0.08f), 0.0f);

    fireflies.push_back(initialFirefly);

    for (int i = 0; i < 2; i++)
    {
        float x = -10.0f + (rand() % 2001) / 100.0f;
        float y = 1.5f + (rand() % 151) / 100.0f;
        float z = -10.0f + (rand() % 2001) / 100.0f;

        glm::vec3 startPosition(x, y, z);

        glm::vec3 direction(
            (rand() % 201 - 100) / 100.0f,
            (rand() % 61 - 30) / 100.0f,
            (rand() % 201 - 100) / 100.0f
        );

        direction = glm::normalize(direction);

        float speed = 1.0f + (rand() % 100) / 100.0f;

        DrawableObject* object = scene.addObject(sphereModel, kouleProgram, startPosition, glm::vec3(0.08f), 0.0f);

        RandomFirefly firefly;

        firefly.object = object;
        firefly.position = startPosition;
        firefly.direction = direction;
        firefly.speed = speed;
        firefly.changeTimer = 1.0f + (rand() % 200) / 100.0f;

        randomFireflies.push_back(firefly);
    }

    scene.addObject(plainModel, textureProgram, glm::vec3(0.0f, -0.05f, 0.0f), glm::vec3(50.0f, 1.0f, 50.0f), 0.0f, plainTexture);

    scene.addObject(clockObjectModel, blueProgram, glm::vec3(3.0f, 1.0f, 2.0f), glm::vec3(0.2f, 0.2f, -0.2f), 0.0f);

    skybox = new Skybox(
        "models/skybox/cubemap/px.jpg",
        "models/skybox/cubemap/nx.jpg",
        "models/skybox/cubemap/py.jpg",
        "models/skybox/cubemap/ny.jpg",
        "models/skybox/cubemap/pz.jpg",
        "models/skybox/cubemap/nz.jpg",
        skyboxProgram
    );

    scene.setSkybox(skybox);

    shrekObject = scene.addObject(shrekModel, textureProgram, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.0f, shrekTexture);

    fionaObject = scene.addObject(fionaModel, textureProgram, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.0f, fionaTexture);
}



void ForestScene::update(float deltaTime, float currentTime)
{
    for (int i = 0; i < randomFireflies.size(); i++)
    {
        RandomFirefly& firefly = randomFireflies[i];

        firefly.changeTimer -= deltaTime;

        if (firefly.changeTimer <= 0.0f)
        {
            glm::vec3 newDirection((rand() % 201 - 100) / 100.0f, (rand() % 61 - 30) / 100.0f, (rand() % 201 - 100) / 100.0f);

            if (glm::length(newDirection) > 0.001f)
            {
                firefly.direction = glm::normalize(newDirection);
            }

            firefly.changeTimer = 1.0f + (rand() % 200) / 100.0f;
        }

        firefly.position += firefly.direction * firefly.speed * deltaTime;

        if (firefly.position.x < -10.0f)
        {
            firefly.position.x = -10.0f;
            firefly.direction.x = std::abs(firefly.direction.x);
        }
        else if (firefly.position.x > 10.0f)
        {
            firefly.position.x = 10.0f;
            firefly.direction.x = -std::abs(firefly.direction.x);
        }

        if (firefly.position.y < 1.5f)
        {
            firefly.position.y = 1.5f;
            firefly.direction.y = std::abs(firefly.direction.y);
        }
        else if (firefly.position.y > 3.0f)
        {
            firefly.position.y = 3.0f;
            firefly.direction.y = -std::abs(firefly.direction.y);
        }

        if (firefly.position.z < -10.0f)
        {
            firefly.position.z = -10.0f;
            firefly.direction.z = std::abs(firefly.direction.z);
        }
        else if (firefly.position.z > 10.0f)
        {
            firefly.position.z = 10.0f;
            firefly.direction.z = -std::abs(firefly.direction.z);
        }

        glm::mat4 matrix(1.0f);

        matrix = glm::translate(matrix, firefly.position);
        matrix = glm::scale(matrix, glm::vec3(0.08f));

        firefly.object->setModelMatrix(matrix);
    }

    float speed = 0.5f;
    float radius = 5.0f;

    float x = cos(currentTime * speed) * radius;
    float z = sin(currentTime * speed) * radius;
    float y = 1.7f + sin(currentTime * speed * 2.0f) * 0.5f;

    orbitingLightPosition = glm::vec3(x, y, z);

    if (!fireflies.empty() && fireflies[0] != nullptr)
    {
        glm::mat4 fireflyMatrix(1.0f);

        fireflyMatrix = glm::translate(fireflyMatrix, orbitingLightPosition);

        fireflyMatrix = glm::scale(fireflyMatrix, glm::vec3(0.08f));

        fireflies[0]->setModelMatrix(fireflyMatrix);
    }

    if (movementPointCount == 2 && fireflies.size() > 1 && fireflies[1] != nullptr)
    {
        if (!movementStarted)
        {
            movementStartTime = currentTime;
            movementStarted = true;
        }

        float elapsedTime = currentTime - movementStartTime;

        float movement = fmod(elapsedTime * 0.25f, 2.0f);

        float t;

        if (movement <= 1.0f)
            t = movement;
        else
            t = 2.0f - movement;

        glm::vec3 position = pointA + t * (pointB - pointA);

        glm::mat4 matrix(1.0f);

        matrix = glm::translate(matrix, position);
        matrix = glm::scale(matrix, glm::vec3(0.08f));

        fireflies[1]->setModelMatrix(matrix);
    }

    if (bezierPointCount == 4 && shrekObject != nullptr)
    {
        if (!bezierMovementStarted)
        {
            bezierStartTime = currentTime;
            bezierMovementStarted = true;
        }

        float elapsedTime = currentTime - bezierStartTime;

        float movement = fmod(elapsedTime * 0.25f, 2.0f);

        float t;

        if (movement <= 1.0f)
            t = movement;
        else
            t = 2.0f - movement;

        glm::vec3 position = calculateBezier(bezierPoints, t);

        glm::mat4 matrix(1.0f);

        matrix = glm::translate(matrix, position);
        matrix = glm::scale(matrix, glm::vec3(1.0f));

        shrekObject->setModelMatrix(matrix);
    }

    if (splinePointCount == 7 && fionaObject != nullptr)
    {
        if (!splineMovementStarted)
        {
            splineStartTime = currentTime;
            splineMovementStarted = true;
        }

        float elapsedTime = currentTime - splineStartTime;

        float movement = fmod(elapsedTime * 0.25f, 2.0f);

        float t;

        if (movement <= 1.0f)
            t = movement;
        else
            t = 2.0f - movement;

        glm::vec3 position = calculateBezierSpline(splinePoints, t);

        glm::mat4 matrix(1.0f);

        matrix = glm::translate(matrix, position);
        matrix = glm::scale(matrix, glm::vec3(1.0f));

        fionaObject->setModelMatrix(matrix);
    }
}


DrawableObject* ForestScene::getShrekObject()
{
    return shrekObject;
}

DrawableObject* ForestScene::getFionaObject()
{
    return fionaObject;
}

DrawableObject* ForestScene::getInitialFirefly()
{
    return initialFirefly;
}

std::vector<DrawableObject*>& ForestScene::getFireflies()
{
    return fireflies;
}

std::vector<RandomFirefly>& ForestScene::getRandomFireflies()
{
    return randomFireflies;
}

glm::vec3 ForestScene::getOrbitingLightPosition()
{
    return orbitingLightPosition;
}

void ForestScene::beginMovementInput()
{
    movementPointCount = 0;
    movementStarted = false;
}

bool ForestScene::addMovementPoint(glm::vec3 position)
{
    if (movementPointCount == 0)
    {
        pointA = position;
        movementPointCount = 1;
        return false;
    }

    if (movementPointCount == 1)
    {
        pointB = position;
        movementPointCount = 2;

        movementStarted = false;

        createMovingFirefly();

        return true;
    }

    return false;
}

void ForestScene::beginBezierInput()
{
    bezierPointCount = 0;
    bezierMovementStarted = false;
}

bool ForestScene::addBezierPoint(glm::vec3 position)
{
    if (bezierPointCount >= 4)
        return true;

    bezierPoints[bezierPointCount] = position;
    bezierPointCount++;

    if (bezierPointCount == 4)
    {
        bezierMovementStarted = false;
        return true;
    }

    return false;
}

void ForestScene::beginSplineInput()
{
    splinePointCount = 0;
    splineMovementStarted = false;
}

bool ForestScene::addSplinePoint(glm::vec3 position)
{
    if (splinePointCount >= 7)
        return true;

    splinePoints[splinePointCount] = position;
    splinePointCount++;

    if (splinePointCount == 7)
    {
        splineMovementStarted = false;
        return true;
    }

    return false;
}

void ForestScene::createMovingFirefly()
{
    Model* sphereModel = resources->getModelManager()->addModel((float*)sphere, sizeof(sphere), 6);

    ShaderProgram* kouleProgram = resources->getShader("koule");

    DrawableObject* firefly = scene.addObject(sphereModel, kouleProgram, pointA, glm::vec3(0.08f), 0.0f);

    fireflies.push_back(firefly);
}