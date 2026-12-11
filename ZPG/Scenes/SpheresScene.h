#pragma once

#include "BaseScene.h"
#include "../Material.h"

class SpheresScene : public BaseScene
{
public:
    SpheresScene(ResourceManager* resources);

    void create() override;
};
