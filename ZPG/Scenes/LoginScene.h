#pragma once

#include "BaseScene.h"

class LoginScene : public BaseScene
{
public:
    LoginScene(ResourceManager* resources);

    void create() override;
};
