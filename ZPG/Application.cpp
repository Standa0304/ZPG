#include "Application.h"
#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include "models/sphere.h"
#include <cstdlib>
#include <glm/gtc/matrix_transform.hpp>

Application::Application()
    : window(nullptr),
      normalProgram(nullptr),
      blueProgram(nullptr),
      ambientProgram(nullptr),
      lambertProgram(nullptr),
      phongProgram(nullptr),
      multiphongProgram(nullptr),
      blinnProgram(nullptr),
      kouleProgram(nullptr),
      textureProgram(nullptr),
      skyboxProgram(nullptr),
      resourceManager(),
      sceneManager(&resourceManager),
      inputManager(&sceneManager, &resourceManager),
      camera(nullptr),
      light(nullptr),
      settingBezierPoints(false),
      settingSplinePoints(false),
      settingMovementPoints(false),
      lightUBO(0),
      rightMousePressed(false),
      lastMouseX(0.0),
      lastMouseY(0.0),
      lastFrameTime(0.0f)
{
}
Application::~Application() {
    delete camera;
    delete light;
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

    inputManager.initialize(window);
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

    resourceManager.createShaders();

    normalProgram = resourceManager.getShader("normal");
    blueProgram = resourceManager.getShader("blue");
    ambientProgram = resourceManager.getShader("ambient");
    lambertProgram = resourceManager.getShader("lambert");
    phongProgram = resourceManager.getShader("phong");
    multiphongProgram = resourceManager.getShader("multiphong");
    blinnProgram = resourceManager.getShader("blinn");
    kouleProgram = resourceManager.getShader("koule");
    textureProgram = resourceManager.getShader("texture");
    skyboxProgram = resourceManager.getShader("skybox");

    camera = new Camera(normalProgram);

    inputManager.setCamera(camera);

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

    multiphongProgram->setUniform("flashlightOn", inputManager.isFlashlightOn());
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

    textureProgram->setUniform("flashlightOn", inputManager.isFlashlightOn());
    textureProgram->setUniform("spotPosition", camera->getPosition());
    textureProgram->setUniform("spotDir", camera->getFront());


}


void Application::createScenes()
{
    sceneManager.createScenes();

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

if (sceneManager.getCurrentScene() != nullptr)       
{
            int width;
            int height;

            glfwGetFramebufferSize(window, &width, &height);

            if (height > 0)
            {
                float aspectRatio = (float)width / (float)height;

                sceneManager.update(deltaTime, currentFrame);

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
                multiphongProgram->setUniform("flashlightOn", inputManager.isFlashlightOn());

                textureProgram->use();

                textureProgram->setUniform("spotPosition", camera->getPosition());
                textureProgram->setUniform("spotDir", camera->getFront());
                textureProgram->setUniform("flashlightOn", inputManager.isFlashlightOn());
                textureProgram->setUniform("viewPosition", camera->getPosition());

                if (sceneManager.getCurrentScene() == sceneManager.getScene(3))
                {
                    light->setPosition(sceneManager.getOrbitingLightPosition());

                    phongProgram->setLight(light);

                    updateLightUBO();
                }
                sceneManager.getCurrentScene()->draw();
            }
        }

    
        glfwPollEvents();
        glfwSwapBuffers(window);
    }
}

void Application::error_callback(int error, const char* description) { fputs(description, stderr); }

void Application::window_focus_callback(GLFWwindow* window, int focused) { printf("window_focus_callback\n"); }

void Application::window_iconify_callback(GLFWwindow* window, int iconified) { printf("window_iconify_callback\n"); }

void Application::window_size_callback(GLFWwindow* window, int width, int height) {
    printf("resize %d,%d\n", width, height);
}
void Application::framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);

        printf("Framebuffer: %d x %d\n", width, height);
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

    if (sceneManager.getCurrentScene() == sceneManager.getScene(3))
    {
        std::vector<RandomFirefly>& randomFireflies =
            sceneManager.getRandomFireflies();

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
    }

    glBindBuffer(GL_UNIFORM_BUFFER, lightUBO);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(lights), lights);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}