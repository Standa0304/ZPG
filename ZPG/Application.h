#pragma once
#include "ResourceManager.h"
#include "SceneManager.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include "Shader.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "DrawableObject.h"
#include "Scene.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "ModelManager.h"
#include "Camera.h"
#include "Light.h"
#include "InputManager.h"

struct LightData
{
    glm::vec4 position;
    glm::vec4 diffuse;
    glm::vec4 specular;
};

class Application {
public:
    Application();
    ~Application();

    void initialization();
    void createShaders();
    void createScenes();
    void run();

private:
    GLFWwindow* window;

    ShaderProgram* normalProgram;
    ShaderProgram* blueProgram;
    ShaderProgram* ambientProgram;
    ShaderProgram* lambertProgram;
    ShaderProgram* phongProgram;
    ShaderProgram* multiphongProgram;
    ShaderProgram* blinnProgram;
    ShaderProgram* kouleProgram;
    ShaderProgram* textureProgram;
    ShaderProgram* skyboxProgram;

    ResourceManager resourceManager;
    SceneManager sceneManager;
    InputManager inputManager;

    Camera* camera;
    Light* light;

    bool settingBezierPoints;

    bool settingSplinePoints;

    bool settingMovementPoints;

    GLuint lightUBO;
    bool rightMousePressed;
    double lastMouseX;
    double lastMouseY;
    float lastFrameTime;

    void createLightUBO();
    void updateLightUBO();
    static void error_callback(int error, const char* description);
    static void window_focus_callback(GLFWwindow* window, int focused);
    static void window_iconify_callback(GLFWwindow* window, int iconified);
    static void window_size_callback(GLFWwindow* window, int width, int height);
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
};
