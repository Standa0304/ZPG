#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdio>

#include "Camera.h"
#include "SceneManager.h"
#include "ResourceManager.h"

class InputManager
{
private:
    GLFWwindow* window;

    Camera* camera;
    SceneManager* sceneManager;
    ResourceManager* resourceManager;

    bool rightMousePressed;
    bool settingBezierPoints;
    bool settingSplinePoints;
    bool settingMovementPoints;

    bool scaleOnClick;
    bool spawnFireflyOnClick;
    bool flashlightOn;

    double lastMouseX;
    double lastMouseY;

public:
    InputManager(
        SceneManager* sceneManager,
        ResourceManager* resourceManager
    );

    void initialize(GLFWwindow* window);
    void setCamera(Camera* camera);

    bool isFlashlightOn() const;

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

    static void cursor_callback(GLFWwindow* window, double x, double y);

    static void button_callback(GLFWwindow* window, int button, int action, int mods);
};
