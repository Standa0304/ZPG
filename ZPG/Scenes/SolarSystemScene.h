#pragma once

#include "BaseScene.h"
#include "../CompositeTransformation.h"
#include "../Rotation.h"

class SolarSystemScene : public BaseScene
{
private:
    CompositeTransformation earthOrbitTransform;
    CompositeTransformation earthLocalTransform;
    CompositeTransformation moonLocalTransform;

    Rotation* earthOrbitRotation = nullptr;
    Rotation* earthSelfRotation = nullptr;
    Rotation* moonOrbitRotation = nullptr;

    DrawableObject* earthObject = nullptr;
    DrawableObject* moonObject = nullptr;

public:
    SolarSystemScene(ResourceManager* resources);

    void create() override;
    void update(float deltaTime, float currentTime) override;

    DrawableObject* getEarthObject();
    DrawableObject* getMoonObject();
};
