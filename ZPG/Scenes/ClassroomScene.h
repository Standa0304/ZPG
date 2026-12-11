#pragma once

#include "BaseScene.h"

class ClassroomScene : public BaseScene
{
public:
    ClassroomScene(ResourceManager* resources);

    void create() override;
};
