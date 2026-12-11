#pragma once

#include "../Scene.h"
#include "../ResourceManager.h"

class BaseScene
{
protected:
    ResourceManager* resources;
    Scene scene;

public:
    BaseScene(ResourceManager* resources)
        : resources(resources)
    {
    }

    virtual ~BaseScene() = default;

    virtual void create() = 0;

    virtual void update(float deltaTime, float currentTime)
    {
    }

    Scene* getScene()
    {
        return &scene;
    }
};
