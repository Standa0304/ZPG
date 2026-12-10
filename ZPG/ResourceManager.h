#pragma once

#include <map>
#include <string>

#include "ShaderProgram.h"
#include "ModelManager.h"

class ResourceManager
{
private:
    std::map<std::string, ShaderProgram*> shaders;
    ModelManager modelManager;

public:
    ResourceManager();
    ~ResourceManager();

    void createShaders();

    ShaderProgram* getShader(const std::string& name);

    ModelManager* getModelManager();
};
