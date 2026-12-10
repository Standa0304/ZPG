#pragma once

#include "ShaderProgram.h"
#include "ModelManager.h"

class ResourceManager
{
public:
    ResourceManager();
    ~ResourceManager();

    void createShaders();

    ShaderProgram* getNormalProgram();
    ShaderProgram* getBlueProgram();
    ShaderProgram* getAmbientProgram();
    ShaderProgram* getLambertProgram();
    ShaderProgram* getPhongProgram();
    ShaderProgram* getMultiPhongProgram();
    ShaderProgram* getBlinnProgram();
    ShaderProgram* getKouleProgram();
    ShaderProgram* getTextureProgram();
    ShaderProgram* getSkyboxProgram();

    ModelManager& getModelManager();

private:
    ShaderProgram* normalProgram;
    ShaderProgram* blueProgram;
    ShaderProgram* ambientProgram;
    ShaderProgram* lambertProgram;
    ShaderProgram* phongProgram;
    ShaderProgram* multiphongProgram;
    ShaderProgram* blinnProgram;
    ShaderProgram* kouleProgram;
    ShaderProgram* textureProgram;
    ShaderProgram* skyboxProgram;

    ModelManager modelManager;
};
