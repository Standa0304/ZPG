#include "InputManager.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "models/sphere.h"

InputManager::InputManager(
    SceneManager* sceneManager,
    ResourceManager* resourceManager
)
    : window(nullptr),
      camera(nullptr),
      sceneManager(sceneManager),
      resourceManager(resourceManager),
      rightMousePressed(false),
      settingBezierPoints(false),
      settingSplinePoints(false),
      settingMovementPoints(false),
      scaleOnClick(false),
      spawnFireflyOnClick(false),
      flashlightOn(false),
      lastMouseX(0.0),
      lastMouseY(0.0)
{
}

void InputManager::initialize(GLFWwindow* window)
{
    this->window = window;

    glfwSetWindowUserPointer(window, this);

    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, cursor_callback);
    glfwSetMouseButtonCallback(window, button_callback);
}

void InputManager::setCamera(Camera* camera)
{
    this->camera = camera;
}

bool InputManager::isFlashlightOn() const
{
    return flashlightOn;
}

void InputManager::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods
)
{
    InputManager* input = static_cast<InputManager*>(glfwGetWindowUserPointer(window));

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }

    if (action != GLFW_PRESS)
        return;

    if (key == GLFW_KEY_1) input->sceneManager->setScene(1);
    if (key == GLFW_KEY_2) input->sceneManager->setScene(2);
    if (key == GLFW_KEY_3) input->sceneManager->setScene(3);
    if (key == GLFW_KEY_4) input->sceneManager->setScene(4);
    if (key == GLFW_KEY_5) input->sceneManager->setScene(5);

    if (key == GLFW_KEY_M)
    {
        input->sceneManager->beginMovementInput();

        input->settingMovementPoints = true;
        input->settingBezierPoints = false;
        input->settingSplinePoints = false;

        input->spawnFireflyOnClick = false;
        input->scaleOnClick = false;
    }

    if (key == GLFW_KEY_K)
    {
        input->sceneManager->beginBezierInput();

        input->settingBezierPoints = true;
        input->settingMovementPoints = false;
        input->settingSplinePoints = false;

        input->spawnFireflyOnClick = false;
        input->scaleOnClick = false;
    }

    if (key == GLFW_KEY_L)
    {
        input->sceneManager->beginSplineInput();

        input->settingSplinePoints = true;
        input->settingBezierPoints = false;
        input->settingMovementPoints = false;

        input->spawnFireflyOnClick = false;
        input->scaleOnClick = false;
    }

    if (key == GLFW_KEY_B)
    {
        input->settingMovementPoints = false;
        input->settingBezierPoints = false;
        input->settingSplinePoints = false;

        input->scaleOnClick = true;
        input->spawnFireflyOnClick = false;
    }

    if (key == GLFW_KEY_N)
    {
        input->settingMovementPoints = false;
        input->settingBezierPoints = false;
        input->settingSplinePoints = false;

        input->scaleOnClick = false;
        input->spawnFireflyOnClick = true;
    }

    if (key == GLFW_KEY_C)
    {
        input->settingMovementPoints = false;
        input->settingBezierPoints = false;
        input->settingSplinePoints = false;

        input->scaleOnClick = false;
        input->spawnFireflyOnClick = false;
    }

    if (key == GLFW_KEY_F)
    {
        input->flashlightOn = !input->flashlightOn;
    }

    printf("key_callback [%d,%d,%d,%d]\n",
        key, scancode, action, mods);
}


void InputManager::cursor_callback(GLFWwindow* window, double x, double y)
{
    InputManager* input =
        static_cast<InputManager*>(glfwGetWindowUserPointer(window));

    if (!input->rightMousePressed)
        return;

    float xOffset = (float)(x - input->lastMouseX);
    float yOffset = (float)(input->lastMouseY - y);

    input->lastMouseX = x;
    input->lastMouseY = y;

    input->camera->rotate(xOffset, yOffset);
}


void InputManager::button_callback(GLFWwindow* window, int button, int action, int mods)
{
    InputManager* input = static_cast<InputManager*>(glfwGetWindowUserPointer(window));

    if (button == GLFW_MOUSE_BUTTON_RIGHT)
    {
        if (action == GLFW_PRESS)
        {
            input->rightMousePressed = true;

            glfwGetCursorPos(window, &input->lastMouseX, &input->lastMouseY);
        }

        if (action == GLFW_RELEASE)
        {
            input->rightMousePressed = false;
        }
    }

    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS)
        return;

    GLbyte color[4];
    GLfloat depth;
    GLuint index;

    double cursorX, cursorY;
    glfwGetCursorPos(window, &cursorX, &cursorY);

    int windowWidth, windowHeight;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    if (windowWidth <= 0 || windowHeight <= 0 || width <= 0 || height <= 0)
        return;

    GLint x = (GLint)(cursorX * width / windowWidth);
    GLint y = (GLint)(cursorY * height / windowHeight);

    int newy = height - y - 1;

    glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);

    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

    glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    auto getWorldPosition = [&]() -> glm::vec3
    {
        glm::mat4 view = input->camera->getViewMatrix();

        float aspectRatio = (float)width / (float)height;

        glm::mat4 projection = input->camera->getProjectionMatrix(aspectRatio);

        glm::vec4 viewPort(0, 0, width, height);

        return glm::unProject(glm::vec3(x, newy, depth), view, projection, viewPort);
    };

    if (input->settingSplinePoints)
    {
        if (depth >= 1.0f)
            return;

        bool finished =
            input->sceneManager->addSplinePoint(getWorldPosition());

        if (finished)
            input->settingSplinePoints = false;
    }
    else if (input->settingBezierPoints)
    {
        if (depth >= 1.0f)
            return;

        bool finished =
            input->sceneManager->addBezierPoint(getWorldPosition());

        if (finished)
            input->settingBezierPoints = false;
    }
    else if (input->settingMovementPoints)
    {
        if (depth >= 1.0f)
            return;

        bool finished =
            input->sceneManager->addMovementPoint(getWorldPosition());

        if (finished)
            input->settingMovementPoints = false;
    }
    else if (input->spawnFireflyOnClick)
    {
        if (depth >= 1.0f)
            return;

        glm::vec3 position = getWorldPosition();

        Model* sphereModel = input->resourceManager->getModelManager()->addModel((float*)sphere, sizeof(sphere), 6);

        ShaderProgram* kouleProgram = input->resourceManager->getShader("koule");

        input->sceneManager->getScene(3)->addObject(sphereModel, kouleProgram, position, glm::vec3(0.08f), 0.0f);
    }
    else
    {
        if (index != 0)
        {
            if (input->scaleOnClick)
            {
                input->sceneManager->getCurrentScene()->scaleObjectByID(index);
            }
            else
            {
                input->sceneManager->getCurrentScene()->removeObjectByID(index);
            }
        }
    }
}
