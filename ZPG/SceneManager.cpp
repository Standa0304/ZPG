#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <cstdlib>
#include "SceneManager.h"
#include "models/sphere.h"
#include "models/tree.h"
#include "models/bushes.h"
#include "models/login.h"
#include "models/candle.h"
#include "models/sun.h"
#include "models/plain.h"
#include "models/clock.h"
#include "models/earth.h"
#include "models/moon.h"
#include "models/shrek/shrek.h"
#include "models/shrek/fiona.h"
#include "models/orangechair.h"
#include "models/sm_door.h"
#include "models/sm_eb408.h"
#include "models/sm_table.h"
#include "models/sm_whiteboard.h"
#include "models/arm_cushion_plates.h"
#include "models/rocket.h"
#include <cstdlib>
#include "CompositeTransformation.h"
#include "Rotation.h"
#include "Translation.h"
#include "Scaling.h"

static glm::vec3 calculateBezier(
    const std::array<glm::vec3, 4>& points, float t)
{
    float oneMinusT = 1.0f - t;

    return
        oneMinusT * oneMinusT * oneMinusT * points[0] +
        3.0f * oneMinusT * oneMinusT * t * points[1] +
        3.0f * oneMinusT * t * t * points[2] +
        t * t * t * points[3];
}

static glm::vec3 calculateBezierSpline(
    const std::array<glm::vec3, 7>& points, float t)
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

SceneManager::SceneManager(ResourceManager* resources)
    : resources(resources),
      currentScene(nullptr),
      skybox(nullptr),
      earthObject(nullptr),
      moonObject(nullptr),
      shrekObject(nullptr),
      fionaObject(nullptr),
      initialFirefly(nullptr),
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

SceneManager::~SceneManager()
{
    delete skybox;
}

std::vector<DrawableObject*>& SceneManager::getFireflies()
{
    return fireflies;
}

std::vector<RandomFirefly>& SceneManager::getRandomFireflies()
{
    return randomFireflies;
}

void SceneManager::setScene(int sceneNumber)
{
    switch (sceneNumber)
    {
        case 1:
            currentScene = &scene1;
            break;

        case 2:
            currentScene = &scene2;
            break;

        case 3:
            currentScene = &scene3;
            break;

        case 4:
            currentScene = &scene4;
            break;

        case 5:
            currentScene = &scene5;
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
        case 1: return &scene1;
        case 2: return &scene2;
        case 3: return &scene3;
        case 4: return &scene4;
        case 5: return &scene5;
        default: return nullptr;
    }
}

DrawableObject* SceneManager::getEarthObject()
{
    return earthObject;
}

DrawableObject* SceneManager::getMoonObject()
{
    return moonObject;
}

DrawableObject* SceneManager::getShrekObject()
{
    return shrekObject;
}

DrawableObject* SceneManager::getFionaObject()
{
    return fionaObject;
}

DrawableObject* SceneManager::getInitialFirefly()
{
    return initialFirefly;
}

void SceneManager::createScenes()
{
    ModelManager& modelManager = *resources->getModelManager();

    ShaderProgram* normalProgram = resources->getShader("normal");
    ShaderProgram* blueProgram = resources->getShader("blue");
    ShaderProgram* phongProgram = resources->getShader("phong");
    ShaderProgram* lambertProgram = resources->getShader("lambert");
    ShaderProgram* multiphongProgram = resources->getShader("multiphong");
    ShaderProgram* kouleProgram = resources->getShader("koule");
    ShaderProgram* textureProgram = resources->getShader("texture");
    ShaderProgram* skyboxProgram = resources->getShader("skybox");

    Model* plainModel = modelManager.addModel((float*)plain, sizeof(plain), 8);
    Texture* plainTexture = new Texture("models/plain.png");


    Model* clockObjectModel = modelManager.addModel((float*)clockModel, sizeof(clockModel), 9);

    Model* sphereModel = modelManager.addModel((float*)sphere, sizeof(sphere), 6);

    DrawableObject* sphere1 = scene2.addObject(sphereModel, phongProgram, glm::vec3(-1.5f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);

    DrawableObject* sphere2 = scene2.addObject(sphereModel, phongProgram, glm::vec3(1.5f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);

    DrawableObject* sphere3 = scene2.addObject(sphereModel, phongProgram, glm::vec3(0.0f, 0.0f, -1.5f), glm::vec3(0.5f), 0.0f);

    DrawableObject* sphere4 = scene2.addObject(sphereModel, phongProgram, glm::vec3(0.0f, 0.0f, 1.5f), glm::vec3(0.5f), 0.0f);

    Material matte(glm::vec3(0.06f), glm::vec3(1.0f, 0.2f, 0.2f), glm::vec3(0.05f), 8.0f);
    Material plastic(glm::vec3(0.06f), glm::vec3(0.2f, 0.3f, 1.0f), glm::vec3(0.8f), 64.0f);
    Material shiny(glm::vec3(0.06f), glm::vec3(0.2f, 1.0f, 0.3f), glm::vec3(1.0f), 128.0f);
    Material neutral(glm::vec3(0.06f), glm::vec3(0.8f, 0.8f, 0.8f), glm::vec3(0.3f), 32.0f);

    Model* sunModel = modelManager.addModel((float*)sun, sizeof(sun), 9);
    Model* earthModel = modelManager.addModel((float*)earth, sizeof(earth), 9);
    Model* moonModel = modelManager.addModel((float*)moon, sizeof(moon), 9);
    Model* rocketModel = modelManager.addModel((float*)rocket, sizeof(rocket), 9);

    sphere1->setMaterial(matte);
    sphere2->setMaterial(plastic);
    sphere3->setMaterial(shiny);
    sphere4->setMaterial(neutral);


    earthOrbitTransform.addTransformation(earthOrbitRotation = new Rotation(0.0f, glm::vec3(0, 1, 0)));

    earthOrbitTransform.addTransformation(new Translation(glm::vec3(4.0f, 0.0f, 0.0f)));


    earthLocalTransform.addTransformation(earthSelfRotation = new Rotation(0.0f, glm::vec3(0, 1, 0)));

    earthLocalTransform.addTransformation(new Scaling(glm::vec3(0.4f)));


    moonLocalTransform.addTransformation(moonOrbitRotation = new Rotation(0.0f, glm::vec3(0, 1, 0)));

    moonLocalTransform.addTransformation(new Translation(glm::vec3(0.5f, 0.0f, 0.0f)));

    moonLocalTransform.addTransformation(new Scaling(glm::vec3(0.1f)));


    earthObject = scene1.addObject(earthModel, phongProgram, glm::vec3(2.5f, 0.0f, 0.0f), glm::vec3(0.2f), 0.0f);

    moonObject = scene1.addObject(moonModel, phongProgram, glm::vec3(3.0f, 0.0f, 0.0f), glm::vec3(0.05f), 0.0f);


    earthObject->setTransformation(&earthLocalTransform, &earthOrbitTransform);

    moonObject->setTransformation(&moonLocalTransform, &earthOrbitTransform);

    scene1.addObject(sunModel, normalProgram, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);
    scene1.addObject(rocketModel, lambertProgram, glm::vec3(3.2f, 0.0f, 0.0f), glm::vec3(0.1f), glm::radians(70.0f));
    Model* treeModel = modelManager.addModel((float*)tree, sizeof(tree), 8);
    Model* candleModel = modelManager.addModel((float*)candle, sizeof(candle), 8);
    Texture* candleTexture = new Texture("models/candle.jpg");

    scene3.addObject(candleModel, textureProgram, glm::vec3(10.0f, 0.0f, -8.0f), glm::vec3(2.0f), 0.0f, candleTexture);
    Texture* treeTexture = new Texture("models/tree.png");

    Model* bushModel = modelManager.addModel((float*)bushes, sizeof(bushes), 9);

    size_t treeGroup = scene3.addInstancedGroup(treeModel, textureProgram, treeTexture);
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

        scene3.addInstanceToGroup(treeGroup, matrix);
    }

    for (int i = 0; i < 80; i++)
    {
        int randomX = -1500 + rand() % 3001;
        int randomZ = -1500 + rand() % 3001;
        int randomScale = 100 + rand() % 81;

        float randX = randomX / 100.0f;
        float randZ = randomZ / 100.0f;
        float randScale = randomScale / 100.0f;

        scene3.addObject(bushModel, multiphongProgram, glm::dvec3(randX, 0.0f, randZ), glm::vec3(randScale), 0.0f);
    }
    initialFirefly = scene3.addObject(sphereModel, kouleProgram, glm::vec3(0.0f, 1.7f, 0.0f), glm::vec3(0.08f), 0.0f);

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

        DrawableObject* object = scene3.addObject(sphereModel, kouleProgram, startPosition, glm::vec3(0.08f), 0.0f);

        RandomFirefly firefly;
        firefly.object = object;
        firefly.position = startPosition;
        firefly.direction = direction;
        firefly.speed = speed;
        firefly.changeTimer = 1.0f + (rand() % 200) / 100.0f;

        randomFireflies.push_back(firefly);
    }

    scene3.addObject(plainModel, textureProgram, glm::vec3(0.0f, -0.05f, 0.0f), glm::vec3(50.0f, 1.0f, 50.0f), 0.0f, plainTexture);

    scene3.addObject(clockObjectModel, blueProgram, glm::vec3(3.0f, 1.0f, 2.0f), glm::vec3(0.2f, 0.2f, -0.2f), 0.0f);

    Texture* shrekTexture = new Texture("models/shrek/shrek.png");
    Texture* fionaTexture = new Texture("models/shrek/fiona.png");

    Texture* chairTexture = new Texture("models/T_OrangeChair_BaseColor.png");
    Texture* doorTexture = new Texture("models/T_door_basecolor.png");
    Texture* tableTexture = new Texture("models/T_Table_BaseColor.png");
    Texture* eb408Texture = new Texture("models/T_EB408.png");
    Texture* whiteboardTexture = new Texture("models/T_Whiteboard_BaseColor.png");
    Texture* chair2Texture = new Texture("models/preview_78361.jpg.png");

    Model* shrekModel = modelManager.addModel((float*)shrek, sizeof(shrek), 8);
    Model* fionaModel = modelManager.addModel((float*)fiona, sizeof(fiona), 8);

    Model* chairModel = modelManager.addModel((float*)orangechair, sizeof(orangechair), 8);
    Model* chair2Model = modelManager.addModel((float*)office_chair_panel_1, sizeof(office_chair_panel_1), 8);

    Model* doorModel = modelManager.addModel((float*)sm_door, sizeof(sm_door), 8);
    Model* tableModel = modelManager.addModel((float*)sm_table, sizeof(sm_table), 8);
    Model* eb408Model = modelManager.addModel((float*)sm_eb408, sizeof(sm_eb408), 8);
    Model* whiteboardModel = modelManager.addModel((float*)sm_whiteboard, sizeof(sm_whiteboard), 8);
    
    skybox = new Skybox(
        "models/skybox/cubemap/px.jpg",
        "models/skybox/cubemap/nx.jpg",
        "models/skybox/cubemap/py.jpg",
        "models/skybox/cubemap/ny.jpg",
        "models/skybox/cubemap/pz.jpg",
        "models/skybox/cubemap/nz.jpg",
        skyboxProgram
    );

    scene3.setSkybox(skybox);
    shrekObject = scene3.addObject(shrekModel, textureProgram, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.0f, shrekTexture);
    fionaObject = scene3.addObject(fionaModel, textureProgram, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.0f, fionaTexture);

    Model* loginModel = modelManager.addModel((float*)loginVertices, sizeof(loginVertices), 6);

    scene4.addObject(loginModel, normalProgram,  glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.6f);

    scene5.addObject(eb408Model, textureProgram,  glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.0f, eb408Texture);
    scene5.addObject(doorModel, textureProgram,  glm::vec3(-2.41f, 0.0f, 7.6f), glm::vec3(1.0f), 0.0f, doorTexture);
    scene5.addObject(whiteboardModel, textureProgram,  glm::vec3(-3.5f, 0.0f, 3.0f), glm::vec3(1.0f), 0.0f, whiteboardTexture);
    float chairX[] = { 2.9f, 1.3f, -0.3f };

    for (int row = 0; row < 3; row++)
    {
        for (int i = 0; i < 6; i++)
        {
            float x = chairX[row];
            float z = 1.0f + i * 0.8f;

            scene5.addObject(chairModel, textureProgram, glm::vec3(x, 0.0f, z), glm::vec3(1.0f), glm::radians(270.0f), chairTexture);
        }
    }

    float tableX[] = { 2.6f, 1.0f, -0.6f };

    for (int row = 0; row < 3; row++)
    {
        for (int i = 0; i < 3; i++)
        {
            float x = tableX[row];
            float z = 1.4f + i * 1.6f;

            scene5.addObject(
                tableModel,
                textureProgram,
                glm::vec3(x, 0.0f, z),
                glm::vec3(1.0f),
                glm::radians(90.0f),
                tableTexture
            );
        }
    }
    scene5.addObject(tableModel, textureProgram,  glm::vec3(-2.8f, 0.0f, 1.4f), glm::vec3(1.0f), glm::radians(270.0f), tableTexture);
    scene5.addObject(chair2Model, textureProgram,  glm::vec3(-3.2f, 0.0f, 1.4f), glm::vec3(1.0f), glm::radians(90.0f), chair2Texture);


    setScene(1);
}


void SceneManager::update(float deltaTime, float currentTime)
{
    if (currentScene == &scene1)
    {
        earthOrbitRotation->setAngle(currentTime * 1.0f);

        earthSelfRotation->setAngle(currentTime * 0.2f);

        moonOrbitRotation->setAngle(currentTime * 0.2f);
    }

    if (currentScene == &scene3)
    {

        for (int i = 0; i < randomFireflies.size(); i++)
        {
            RandomFirefly& firefly = randomFireflies[i];

            firefly.changeTimer -= deltaTime;

            if (firefly.changeTimer <= 0.0f)
            {
                glm::vec3 newDirection(
                    (rand() % 201 - 100) / 100.0f,
                    (rand() % 61 - 30) / 100.0f,
                    (rand() % 201 - 100) / 100.0f
                );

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

        if (movementPointCount == 2 &&
            fireflies.size() > 1 &&
            fireflies[1] != nullptr)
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
}


void SceneManager::beginMovementInput()
{
    movementPointCount = 0;
    movementStarted = false;
}

bool SceneManager::addMovementPoint(glm::vec3 position)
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

void SceneManager::beginBezierInput()
{
    bezierPointCount = 0;
    bezierMovementStarted = false;
}

bool SceneManager::addBezierPoint(glm::vec3 position)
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

void SceneManager::beginSplineInput()
{
    splinePointCount = 0;
    splineMovementStarted = false;
}

bool SceneManager::addSplinePoint(glm::vec3 position)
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

void SceneManager::createMovingFirefly()
{
    Model* sphereModel = resources->getModelManager()->addModel((float*)sphere, sizeof(sphere), 6);

    ShaderProgram* kouleProgram = resources->getShader("koule");

    DrawableObject* firefly = scene3.addObject(sphereModel, kouleProgram, pointA, glm::vec3(0.08f), 0.0f);

    fireflies.push_back(firefly);
}

glm::vec3 SceneManager::getOrbitingLightPosition()
{
    return orbitingLightPosition;
}
