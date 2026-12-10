#include "SceneManager.h"

SceneManager::SceneManager()
{
    activeScene = nullptr;
}

SceneManager::~SceneManager()
{
    for (auto& scene : scenes)
    {
        delete scene.second;
    }

    scenes.clear();
}

void SceneManager::addScene(int sceneID, Scene* scene)
{
    scenes[sceneID] = scene;
}

void SceneManager::setActiveScene(int sceneID)
{
    auto it = scenes.find(sceneID);

    if (it != scenes.end())
    {
        activeScene = it->second;
    }
}

Scene* SceneManager::getActiveScene()
{
    return activeScene;
}

void SceneManager::draw()
{
    if (activeScene != nullptr)
    {
        activeScene->draw();
    }
}
