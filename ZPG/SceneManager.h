#pragma once

#include "Scene.h"
#include <map>

class SceneManager
{
public:
    SceneManager();
    ~SceneManager();

    void addScene(int sceneID, Scene* scene);

    void setActiveScene(int sceneID);

    Scene* getActiveScene();

    void draw();

private:
    std::map<int, Scene*> scenes;

    Scene* activeScene;
};
