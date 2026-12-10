#include "Application.h"
#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include "models/sphere.h"
#include "models/tree.h"
#include "models/bushes.h"
#include <cstdlib>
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
#include <glm/gtc/matrix_transform.hpp>
#include "models/rocket.h"
#include <cmath>

glm::vec3 calculateBezier(
    const std::array<glm::vec3, 4>& points, float t)
{
    float oneMinusT = 1.0f - t;

    glm::vec3 position = oneMinusT * oneMinusT * oneMinusT * points[0] + 3.0f * oneMinusT * oneMinusT * t * points[1] + 3.0f * oneMinusT * t * t * points[2] + t * t * t * points[3];

    return position;
}

glm::vec3 calculateBezierSpline(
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

static bool scaleOnClick = false;
static bool flashlightOn = false;
static bool spawnFireflyOnClick = false;

Application::Application() : window(nullptr), normalProgram(nullptr), blueProgram(nullptr),
ambientProgram(nullptr), lambertProgram(nullptr), phongProgram(nullptr), multiphongProgram(nullptr), 
blinnProgram(nullptr), kouleProgram(nullptr), textureProgram(nullptr), skyboxProgram(nullptr), camera(nullptr), 
light(nullptr), skybox(nullptr), earthObject(nullptr), moonObject(nullptr), pointA(0.0f), pointB(0.0f), 
shrekObject(nullptr), fionaObject(nullptr), bezierStartTime(0.0f), bezierMovementStarted(false), 
splinePointCount(0), settingSplinePoints(false), splineStartTime(0.0f), splineMovementStarted(false), 
movementPointCount(0), settingMovementPoints(false), rightMousePressed(false), lastMouseX(0.0), 
lastMouseY(0.0), lastFrameTime(0.0f), lightUBO(0), currentScene(nullptr){}
Application::~Application() {
    delete camera;
    delete light;
    delete normalProgram;
    delete blueProgram;
    delete ambientProgram;
    delete lambertProgram; 
    delete phongProgram; 
    delete multiphongProgram; 
    delete blinnProgram; 
    delete kouleProgram; 
    delete skybox;
    delete skyboxProgram; 
    glDeleteBuffers(1, &lightUBO);
    if (window) glfwDestroyWindow(window);
    glfwTerminate();
}

void Application::initialization() {
    glfwSetErrorCallback(error_callback);
    if (!glfwInit()) { exit(EXIT_FAILURE); }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(800, 600, "ZPG", nullptr, nullptr);
    if (!window) {
        fprintf(stderr, "ERROR: could not create GLFW window\n");
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        printf("GLAD initialization failed\n");

        glfwTerminate();
        exit(EXIT_FAILURE);
    }


    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
    printf("Vendor: %s\n", glGetString(GL_VENDOR));
    printf("Renderer: %s\n", glGetString(GL_RENDERER));
    printf("GLSL: %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    glfwSetWindowUserPointer(window, this);

    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, cursor_callback);
    glfwSetMouseButtonCallback(window, button_callback);
    glfwSetWindowFocusCallback(window, window_focus_callback);
    glfwSetWindowIconifyCallback(window, window_iconify_callback);
    glfwSetWindowSizeCallback(window, window_size_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
}

void Application::createShaders()
{

    Shader* vertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/basic.vert");

    Shader* textureVertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/texture.vert");

    Shader* textureFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/texture.frag");

    Shader* lightVertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/light.vert");

    Shader* clockvertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/clock.vert");

    Shader* fragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/basic.frag");

    Shader* ambientFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/ambient.frag");

    Shader* lambertFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/lambert.frag");

    Shader* phongFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/phong.frag");

    Shader* multiphongFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/multiphong.frag");

    Shader* blinnFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/blinn.frag");

    Shader* kouleFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/koule.frag");

    Shader* blueFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/blue.frag");

    Shader* skyboxVertexShader = 
        new Shader(GL_VERTEX_SHADER,"shaders/skybox.vert");

    Shader* skyboxFragmentShader = 
    new Shader(GL_FRAGMENT_SHADER, "shaders/skybox.frag");

    normalProgram = new ShaderProgram(*vertexShader, *fragmentShader);

    blueProgram = new ShaderProgram(*clockvertexShader, *blueFragmentShader);

    ambientProgram = new ShaderProgram(*lightVertexShader, *ambientFragmentShader);

    lambertProgram = new ShaderProgram(*lightVertexShader, *lambertFragmentShader);

    phongProgram = new ShaderProgram(*lightVertexShader, *phongFragmentShader);

    multiphongProgram = new ShaderProgram(*lightVertexShader, *multiphongFragmentShader);

    blinnProgram = new ShaderProgram(*lightVertexShader, *blinnFragmentShader);

    kouleProgram = new ShaderProgram(*lightVertexShader, *kouleFragmentShader);

    textureProgram = new ShaderProgram(*textureVertexShader, *textureFragmentShader);

    skyboxProgram = new ShaderProgram(*skyboxVertexShader, *skyboxFragmentShader);

    delete vertexShader;
    delete fragmentShader;
    delete blueFragmentShader;
    delete clockvertexShader;
    delete ambientFragmentShader;
    delete phongFragmentShader;
    delete multiphongFragmentShader;
    delete lambertFragmentShader;
    delete blinnFragmentShader;
    delete lightVertexShader;
    delete skyboxFragmentShader;
    delete skyboxVertexShader;
    delete textureFragmentShader;
    delete textureVertexShader;

    camera = new Camera(normalProgram);

    ambientProgram->use();
    ambientProgram->setUniform("ambientStrength", 0.8f);

    light = new Light();
    lambertProgram->setLight(light);
    phongProgram->setLight(light);
    blinnProgram->setLight(light);
    normalProgram->setCamera(camera);
    blueProgram->setCamera(camera);
    ambientProgram->setCamera(camera);
    lambertProgram->setCamera(camera);
    phongProgram->setCamera(camera);
    multiphongProgram->setCamera(camera);
    blinnProgram->setCamera(camera);
    textureProgram->setCamera(camera);
    kouleProgram->setCamera(camera);
    skyboxProgram->setCamera(camera);

    createLightUBO();

    multiphongProgram->use();
    multiphongProgram->setUniform("numberOfLights", 5);

    multiphongProgram->setUniform("ambientStrength", light->getAmbientStrength());
    multiphongProgram->setUniform("diffuseStrength", light->getDiffuseStrength());
    multiphongProgram->setUniform("specularStrength", light->getSpecularStrength());

    multiphongProgram->setUniform("constantAttenuation", light->getConstantAttenuation());
    multiphongProgram->setUniform("linearAttenuation", light->getLinearAttenuation());
    multiphongProgram->setUniform("quadraticAttenuation", light->getQuadraticAttenuation());
    multiphongProgram->setUniform("spotColor", glm::vec3(1.0f, 0.95f, 0.8f));

    multiphongProgram->setUniform("flashlightOn", flashlightOn);
    multiphongProgram->setUniform("spotPosition", camera->getPosition());
    multiphongProgram->setUniform("spotDir", camera->getFront());  

    textureProgram->use();
    textureProgram->setUniform("numberOfLights", 5);

    textureProgram->setUniform("ambientStrength", light->getAmbientStrength());
    textureProgram->setUniform("diffuseStrength", light->getDiffuseStrength());
    textureProgram->setUniform("specularStrength", light->getSpecularStrength());

    textureProgram->setUniform("constantAttenuation", light->getConstantAttenuation());
    textureProgram->setUniform("linearAttenuation", light->getLinearAttenuation());
    textureProgram->setUniform("quadraticAttenuation", light->getQuadraticAttenuation());

    textureProgram->setUniform("spotColor", glm::vec3(1.0f, 0.95f, 0.8f));

    textureProgram->setUniform("flashlightOn", flashlightOn);
    textureProgram->setUniform("spotPosition", camera->getPosition());
    textureProgram->setUniform("spotDir", camera->getFront());


}


void Application::createScenes()
{
    Model* plainModel = modelManager.addModel((float*)plain, sizeof(plain), 8);
    Texture* plainTexture = new Texture("models/plain.png");


    Model* clockObjectModel = modelManager.addModel((float*)clockModel, sizeof(clockModel), 9);

    Model* sphereModel = modelManager.addModel((float*)sphere, sizeof(sphere), 6);

    scene2.addObject(sphereModel, phongProgram, glm::vec3(-1.5f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);
    scene2.addObject(sphereModel, phongProgram, glm::vec3( 1.5f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);
    scene2.addObject(sphereModel, phongProgram, glm::vec3(0.0f,  0.0f, -1.5f), glm::vec3(0.5f), 0.0f);
    scene2.addObject(sphereModel, phongProgram, glm::vec3(0.0f,  0.0f,  1.5f), glm::vec3(0.5f), 0.0f);

    Model* sunModel = modelManager.addModel((float*)sun, sizeof(sun), 9);
    Model* earthModel = modelManager.addModel((float*)earth, sizeof(earth), 9);
    Model* moonModel = modelManager.addModel((float*)moon, sizeof(moon), 9);
    Model* rocketModel = modelManager.addModel((float*)rocket, sizeof(rocket), 9);

    earthObject = scene1.addObject(earthModel, phongProgram, glm::vec3(2.5f, 0.0f, 0.0f), glm::vec3(0.2f), 0.0f);
    moonObject = scene1.addObject(moonModel, phongProgram, glm::vec3(3.0f, 0.0f, 0.0f), glm::vec3(0.05f), 0.0f);
    scene1.addObject(sunModel, normalProgram, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.5f), 0.0f);
    scene1.addObject(rocketModel, lambertProgram, glm::vec3(3.2f, 0.0f, 0.0f), glm::vec3(0.1f), glm::radians(70.0f));
    Model* treeModel = modelManager.addModel((float*)tree, sizeof(tree), 8);
    Model* candleModel = modelManager.addModel((float*)candle, sizeof(candle), 8);
    Texture* candleTexture = new Texture("models/candle.jpg");

    scene3.addObject(candleModel, textureProgram, glm::vec3(10.0f, 0.0f, -8.0f), glm::vec3(2.0f), 0.0f, candleTexture);
    Texture* treeTexture = new Texture("models/tree.png");

    Model* bushModel = modelManager.addModel((float*)bushes, sizeof(bushes), 9);

    for (int i = 0; i < 120; i++)
    {
        int randomX = -2000 + rand() % 4001;
        int randomZ = -2000 + rand() % 4001;
        int randomScale = 10 + rand() % 31;

        float randX = randomX / 100.0f;
        float randZ = randomZ / 100.0f;
        float randScale = randomScale / 100.0f;

        scene3.addObject(treeModel, textureProgram, glm::vec3(randX, 0.0f, randZ), glm::vec3(randScale), 0.0f, treeTexture);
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
    fireflies.push_back(scene3.addObject(sphereModel, kouleProgram, glm::vec3(0.0f, 1.7f, 0.0f), glm::vec3(0.08f), 0.0f));
    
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

    scene3.addObject(plainModel, textureProgram, glm::vec3(0.0f, -0.05f, 0.0f), glm::vec3(20.0f, 1.0f, 20.0f), 0.0f, plainTexture);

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


    currentScene = &scene1;
    updateLightUBO();
}

void Application::run() {

    lastFrameTime = (float)glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrameTime;
        lastFrameTime = currentFrame;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        {
            camera->moveForward(deltaTime);
        }

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        {
            camera->moveBackward(deltaTime);
        }

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        {
            camera->moveLeft(deltaTime);
        }

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        {
            camera->moveRight(deltaTime);
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    glm::mat4 M = glm::mat4(1.0f);
    M = glm::translate(M, glm::vec3(-0.5f, 0.0f, -1.0f));
    M = glm::rotate(M, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

    if (currentScene != nullptr)
        {
            int width;
            int height;

            glfwGetFramebufferSize(window, &width, &height);

            if (height > 0)
            {
                float aspectRatio = (float)width / (float)height;

                normalProgram->updateCamera(aspectRatio);
                blueProgram->updateCamera(aspectRatio);
                ambientProgram->updateCamera(aspectRatio);
                lambertProgram->updateCamera(aspectRatio);
                phongProgram->updateCamera(aspectRatio);
                multiphongProgram->updateCamera(aspectRatio);
                blinnProgram->updateCamera(aspectRatio);
                textureProgram->updateCamera(aspectRatio);                    
                kouleProgram->updateCamera(aspectRatio);
                skyboxProgram->updateCamera(aspectRatio);
                textureProgram->updateCamera(aspectRatio);
                
                multiphongProgram->use();

                multiphongProgram->setUniform("spotPosition", camera->getPosition());
                multiphongProgram->setUniform("spotDir", camera->getFront());
                multiphongProgram->setUniform("flashlightOn", flashlightOn);

                textureProgram->use();

                textureProgram->setUniform("spotPosition", camera->getPosition());
                textureProgram->setUniform("spotDir", camera->getFront());
                textureProgram->setUniform("flashlightOn", flashlightOn);
                textureProgram->setUniform("viewPosition", camera->getPosition());

                if (currentScene == &scene1){
                    float time = (float)glfwGetTime();

                    float earthSpeed = time * 1.0f;
                    float earthSpeedAxis = time * 0.2f;
                    float moonSpeed = time * 0.2f;


                    glm::mat4 earthMatrix(1.0f);

                    earthMatrix = glm::rotate(earthMatrix, earthSpeed, glm::vec3(0.0f, 1.0f, 0.0f));

                    earthMatrix = glm::translate(earthMatrix, glm::vec3(4.0f, 0.0f, 0.0f));

                    earthMatrix = glm::rotate(earthMatrix, earthSpeedAxis, glm::vec3(0.0f, 1.0f, 0.0f));

                    earthMatrix = glm::scale(earthMatrix, glm::vec3(0.4f));


                    glm::mat4 moonMatrix(1.0f);

                    moonMatrix = glm::rotate(moonMatrix, earthSpeed, glm::vec3(0.0f, 1.0f, 0.0f));

                    moonMatrix = glm::translate(moonMatrix, glm::vec3(4.0f, 0.0f, 0.0f));

                    moonMatrix = glm::rotate(moonMatrix, moonSpeed, glm::vec3(0.0f, 1.0f, 0.0f));

                    moonMatrix = glm::translate(moonMatrix, glm::vec3(0.5f, 0.0f, 0.0f));

                    moonMatrix = glm::scale(moonMatrix, glm::vec3(0.1f));

                    earthObject->setModelMatrix(earthMatrix);
                    moonObject->setModelMatrix(moonMatrix);

                    currentScene->draw();

                }else if (currentScene == &scene3){
                    float time = glfwGetTime();

                    float speed = 0.5f;

                    float radius = 5.0f;

                    float x = cos(time * speed) * radius;
                    float z = sin(time * speed) * radius;

                    float y = 1.7f + sin(time * speed * 2.0f) * 0.5f;

                    light->setPosition(glm::vec3(x, y, z));
                    phongProgram->setLight(light);

                    for (int i = 0; i < randomFireflies.size(); i++)
                    {
                        RandomFirefly& firefly = randomFireflies[i];

                        firefly.changeTimer -= deltaTime;

                        if (firefly.changeTimer <= 0.0f)
                        {
                            glm::vec3 newDirection((rand() % 201 - 100) / 100.0f, (rand() % 61 - 30) / 100.0f, (rand() % 201 - 100) / 100.0f);

                            firefly.direction = glm::normalize(newDirection);

                            firefly.changeTimer = 1.0f + (rand() % 200) / 100.0f;
                        }

                        firefly.position += firefly.direction * firefly.speed * deltaTime;

                        if (firefly.position.x < -10.0f)
                        {
                            firefly.position.x = -10.0f;
                            firefly.direction.x = abs(firefly.direction.x);
                        }
                        else if (firefly.position.x > 10.0f)
                        {
                            firefly.position.x = 10.0f;
                            firefly.direction.x = -abs(firefly.direction.x);
                        }

                        if (firefly.position.y < 1.5f)
                        {
                            firefly.position.y = 1.5f;
                            firefly.direction.y = abs(firefly.direction.y);
                        }
                        else if (firefly.position.y > 3.0f)
                        {
                            firefly.position.y = 3.0f;
                            firefly.direction.y = -abs(firefly.direction.y);
                        }

                        if (firefly.position.z < -10.0f)
                        {
                            firefly.position.z = -10.0f;
                            firefly.direction.z = abs(firefly.direction.z);
                        }
                        else if (firefly.position.z > 10.0f)
                        {
                            firefly.position.z = 10.0f;
                            firefly.direction.z = -abs(firefly.direction.z);
                        }

                        glm::mat4 matrix(1.0f);
                        matrix = glm::translate(matrix, firefly.position);
                        matrix = glm::scale(matrix, glm::vec3(0.08f));

                        firefly.object->setModelMatrix(matrix);
                    }

                    updateLightUBO();

                    glm::mat4 fireflyMatrix(1.0f);

                    fireflyMatrix = glm::translate(fireflyMatrix, glm::vec3(x, y, z));
                    fireflyMatrix = glm::scale(fireflyMatrix, glm::vec3(0.08f));

                    fireflies[0]->setModelMatrix(fireflyMatrix);

                    static float movementStartTime = 0.0f;
                    static bool movementStarted = false;

                    if (movementPointCount == 2 && !movementStarted)
                    {
                        movementStartTime = time;
                        movementStarted = true;
                    }

                    if (movementPointCount != 2)
                    {
                        movementStarted = false;
                    }

                    if (movementPointCount == 2 &&
                        fireflies.size() > 1 &&
                        fireflies[1] != nullptr)
                    {
                        float elapsedTime = time - movementStartTime;

                        float movement = fmod(elapsedTime * 0.25f, 2.0f);

                        float t;

                        if (movement <= 1.0f)
                        {
                            t = movement;
                        }
                        else
                        {
                            t = 2.0f - movement;
                        }

                        glm::vec3 position = pointA + t * (pointB - pointA);

                        glm::mat4 movingFireflyMatrix(1.0f);

                        movingFireflyMatrix = glm::translate(movingFireflyMatrix, position);
                        movingFireflyMatrix = glm::scale(movingFireflyMatrix, glm::vec3(0.08f));

                        fireflies[1]->setModelMatrix(movingFireflyMatrix);
                    }

                    if (bezierPointCount == 4 && !bezierMovementStarted)
                    {
                        bezierStartTime = time;
                        bezierMovementStarted = true;
                    }

                    if (bezierPointCount == 4 &&
                        bezierMovementStarted &&
                        shrekObject != nullptr)
                    {
                        float elapsedTime = time - bezierStartTime;

                        float movement = fmod(elapsedTime * 0.25f, 2.0f);

                        float t;

                        if (movement <= 1.0f)
                        {
                            t = movement;
                        }
                        else
                        {
                            t = 2.0f - movement;
                        }

                        glm::vec3 position = calculateBezier(bezierPoints, t);

                        glm::mat4 shrekMatrix(1.0f);

                        shrekMatrix = glm::translate(shrekMatrix, position);
                        shrekMatrix = glm::scale(shrekMatrix, glm::vec3(1.0f));

                        shrekObject->setModelMatrix(shrekMatrix);
                    }

                    if (splinePointCount == 7 && !splineMovementStarted)
                    {
                        splineStartTime = time;
                        splineMovementStarted = true;
                    }

                    if (splinePointCount == 7 &&
                        splineMovementStarted &&
                        fionaObject != nullptr)
                    {
                        float elapsedTime = time - splineStartTime;

                        float movement = fmod(elapsedTime * 0.25f, 2.0f);

                        float t;

                        if (movement <= 1.0f)
                            t = movement;
                        else
                            t = 2.0f - movement;

                        glm::vec3 position = calculateBezierSpline(splinePoints, t);

                        glm::mat4 fionaMatrix(1.0f);
                        fionaMatrix = glm::translate(fionaMatrix, position);
                        fionaMatrix = glm::scale(fionaMatrix, glm::vec3(1.0f));

                        fionaObject->setModelMatrix(fionaMatrix);
                    }

                    currentScene->draw();

                }else
                {
                    currentScene->draw();
                }
            }
        }

    
        glfwPollEvents();
        glfwSwapBuffers(window);
    }
}

void Application::error_callback(int error, const char* description) { fputs(description, stderr); }

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(window, GL_TRUE);
    
    if (action == GLFW_PRESS)
    {
        Application* application = static_cast<Application*>(glfwGetWindowUserPointer(window));

        if (key == GLFW_KEY_1)
        {
            application->currentScene = &application->scene1;
        }

        if (key == GLFW_KEY_2)
        {
            application->currentScene = &application->scene2;
        }

        if (key == GLFW_KEY_3)
        {
            application->currentScene = &application->scene3;
        }

        if (key == GLFW_KEY_4)
        {
            application->currentScene = &application->scene4;
        }

        if (key == GLFW_KEY_5)
        {
            application->currentScene = &application->scene5;
        }

        if (key == GLFW_KEY_M)
        {
            application->settingMovementPoints = true;
            application->movementPointCount = 0;

            spawnFireflyOnClick = false;
            scaleOnClick = false;
        }
        if (key == GLFW_KEY_K)
        {
            application->settingBezierPoints = true;
            application->bezierPointCount = 0;

            application->settingMovementPoints = false;

            application->settingSplinePoints = false;
            application->settingMovementPoints = false;

            spawnFireflyOnClick = false;
            scaleOnClick = false;
        }
        if (key == GLFW_KEY_L)
        {
            application->settingSplinePoints = true;
            application->splinePointCount = 0;

            application->settingBezierPoints = false;
            application->settingMovementPoints = false;

            spawnFireflyOnClick = false;
            scaleOnClick = false;
        }
        if (key == GLFW_KEY_B)
        {
            application->settingMovementPoints = false;
            scaleOnClick = true;
            spawnFireflyOnClick = false;
        }

        if (key == GLFW_KEY_N)
        {
            application->settingMovementPoints = false;
            scaleOnClick = false;
            spawnFireflyOnClick = true;

        }

        if (key == GLFW_KEY_C)
        {
            application->settingMovementPoints = false;
            scaleOnClick = false;
            spawnFireflyOnClick = false;

        }

        if (key == GLFW_KEY_F)
        {
            flashlightOn = !flashlightOn;
        }
    }

    printf("key_callback [%d,%d,%d,%d]\n", key, scancode, action, mods);
}
void Application::window_focus_callback(GLFWwindow* window, int focused) { printf("window_focus_callback\n"); }

void Application::window_iconify_callback(GLFWwindow* window, int iconified) { printf("window_iconify_callback\n"); }

void Application::window_size_callback(GLFWwindow* window, int width, int height) {
    printf("resize %d,%d\n", width, height);
}
void Application::framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);

        printf("Framebuffer: %d x %d\n", width, height);
}

void Application::cursor_callback(GLFWwindow* window, double x, double y) { 
    Application* application = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (!application->rightMousePressed)
    {
        return;
    }

    float xOffset = (float)(x - application->lastMouseX);
    float yOffset = (float)(application->lastMouseY - y);

    application->lastMouseX = x;
    application->lastMouseY = y;

    application->camera->rotate(xOffset, yOffset);
    printf("cursor_callback\n"); 
}

void Application::button_callback(GLFWwindow* window, int button, int action, int mods)
{
    Application* application =
        static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (button == GLFW_MOUSE_BUTTON_RIGHT)
    {
        if (action == GLFW_PRESS)
        {
            application->rightMousePressed = true;

            glfwGetCursorPos(
                window,
                &application->lastMouseX,
                &application->lastMouseY
            );
        }

        if (action == GLFW_RELEASE)
        {
            application->rightMousePressed = false;
        }
    }if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        GLbyte color[4];
        GLfloat depth;
        GLuint index;

        double cursorX, cursorY;
        glfwGetCursorPos(window, &cursorX, &cursorY);

        int windowWidth, windowHeight;
        glfwGetWindowSize(window, &windowWidth, &windowHeight);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        GLint x = (GLint)(cursorX * width / windowWidth);
        GLint y = (GLint)(cursorY * height / windowHeight);

        int newy = height - y - 1;           
        glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
        glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
        glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);
        
        if (application->settingSplinePoints)
        {
            glm::mat4 view = application->camera->getViewMatrix();

            float aspectRatio = (float)width / (float)height;
            glm::mat4 projection = application->camera->getProjectionMatrix(aspectRatio);

            glm::vec4 viewPort(0, 0, width, height);

            if (depth >= 1.0f)
                return;

            glm::vec3 position = glm::unProject(glm::vec3(x, newy, depth), view, projection, viewPort);

            if (application->splinePointCount < 7)
            {
                application->splinePoints[application->splinePointCount] = position;
                application->splinePointCount++;

                if (application->splinePointCount == 7)
                {
                    application->settingSplinePoints = false;
                    application->splineMovementStarted = false;
                }
            }
        }

        else if (application->settingBezierPoints)
        {
            glm::mat4 view = application->camera->getViewMatrix();

            float aspectRatio = (float)width / (float)height;
            glm::mat4 projection = application->camera->getProjectionMatrix(aspectRatio);

            glm::vec4 viewPort(0, 0, width, height);

            if (depth >= 1.0f)
            return;

            glm::vec3 position = glm::unProject(glm::vec3(x, newy, depth), view, projection, viewPort);

            if (application->bezierPointCount < 4)
            {
            application->bezierPoints[application->bezierPointCount] = position;
            application->bezierPointCount++;
                if (application->bezierPointCount == 4)
                {
                application->settingBezierPoints = false;
                application->bezierMovementStarted = false;
                }
            }
        }
        else if (application->settingMovementPoints)
        {
            glm::mat4 view = application->camera->getViewMatrix();

            float aspectRatio = (float)width / (float)height;
            glm::mat4 projection = application->camera->getProjectionMatrix(aspectRatio);

            glm::vec4 viewPort(0, 0, width, height);

            if (depth >= 1.0f)
            return;

            glm::vec3 position = glm::unProject(glm::vec3(x, newy, depth), view, projection, viewPort);

            if (application->movementPointCount == 0)
            {
                application->pointA = position;
                application->movementPointCount = 1;
            }
            else if (application->movementPointCount == 1)
            {
                application->pointB = position;
                application->movementPointCount = 2;

                application->settingMovementPoints = false;

                application->createMovingFirefly();

            }
        }
        else if (spawnFireflyOnClick)
        {
            if (depth >= 1.0f)
                return;

            glm::mat4 view = application->camera->getViewMatrix();

            float aspectRatio = (float)width / (float)height;
            glm::mat4 projection = application->camera->getProjectionMatrix(aspectRatio);

            glm::vec4 viewPort(0, 0, width, height);

            glm::vec3 position = glm::unProject(glm::vec3(x, newy, depth), view, projection, viewPort);

            Model* sphereModel = application->modelManager.addModel((float*)sphere, sizeof(sphere), 6);

            application->scene3.addObject(sphereModel, application->kouleProgram, position, glm::vec3(0.08f), 0.0f);
        }
        else
        {
            if (index != 0)
            {
                if (scaleOnClick)
                {
                    application->currentScene->scaleObjectByID(index);
                }
                else
                {
                    application->currentScene->removeObjectByID(index);   
                }
            }
        }
    }
}

void Application::createMovingFirefly()
{
    Model* sphereModel = modelManager.addModel((float*)sphere, sizeof(sphere), 6);

    DrawableObject* firefly = scene3.addObject(sphereModel, kouleProgram, pointA, glm::vec3(0.08f), 0.0f);

    fireflies.push_back(firefly);
}

void Application::createLightUBO()
{
    const GLuint bindingPoint = 0;

    GLuint blockIndex = glGetUniformBlockIndex(multiphongProgram->getID(), "LightBuffer");

    if (blockIndex == GL_INVALID_INDEX)
    {
        std::cout << "LightBuffer not found!" << std::endl;
        return;
    }

    GLuint textureBlock = glGetUniformBlockIndex(textureProgram->getID(), "LightBuffer");

    if (textureBlock != GL_INVALID_INDEX)
    {
        glUniformBlockBinding(textureProgram->getID(),textureBlock, bindingPoint);
    }

    glUniformBlockBinding(multiphongProgram->getID(), blockIndex, bindingPoint);

    glGenBuffers(1, &lightUBO);

    glBindBuffer(GL_UNIFORM_BUFFER, lightUBO);

    glBufferData(GL_UNIFORM_BUFFER, sizeof(LightData) * 5, nullptr, GL_DYNAMIC_DRAW);

    glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, lightUBO);

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void Application::updateLightUBO()
{
    LightData lights[5] = {};

    lights[0].position = glm::vec4(light->getPosition(), 1.0f);
    lights[0].diffuse = glm::vec4(light->getColor(), 1.0f);
    lights[0].specular = glm::vec4(light->getColor(), 1.0f);

    lights[1].position = glm::vec4(randomFireflies[0].position, 1.0f);
    lights[1].diffuse = glm::vec4(0.9f, 0.65f, 0.2f, 1.0f);
    lights[1].specular = glm::vec4(0.5f, 0.4f, 0.15f, 1.0f);

    lights[2].position = glm::vec4(randomFireflies[1].position, 1.0f);
    lights[2].diffuse = glm::vec4(0.2f, 0.7f, 1.0f, 1.0f);
    lights[2].specular = glm::vec4(0.15f, 0.5f, 0.8f, 1.0f);

    lights[3].position = glm::vec4(10.0f, 2.5f, -8.0f, 1.0f);
    lights[3].diffuse = glm::vec4(1.0f, 0.55f, 0.20f, 1.0f);
    lights[3].specular = glm::vec4(1.0f, 0.75f, 0.40f, 1.0f);

   // lights[4].position = glm::vec4(0.0f, -1.0f, 0.0f, 0.0f);
   // lights[4].diffuse = glm::vec4(0.25f, 0.3f, 0.55f, 1.0f);
   // lights[4].specular = glm::vec4(0.15f, 0.2f, 0.4f, 1.0f);

    glBindBuffer(GL_UNIFORM_BUFFER, lightUBO);

    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(lights), lights);

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}