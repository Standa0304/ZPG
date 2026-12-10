#include "ResourceManager.h"

ResourceManager::ResourceManager()
{
    normalProgram = nullptr;
    blueProgram = nullptr;
    ambientProgram = nullptr;
    lambertProgram = nullptr;
    phongProgram = nullptr;
    multiphongProgram = nullptr;
    blinnProgram = nullptr;
    kouleProgram = nullptr;
    textureProgram = nullptr;
    skyboxProgram = nullptr;
}

ResourceManager::~ResourceManager()
{
    delete normalProgram;
    delete blueProgram;
    delete ambientProgram;
    delete lambertProgram;
    delete phongProgram;
    delete multiphongProgram;
    delete blinnProgram;
    delete kouleProgram;
    delete textureProgram;
    delete skyboxProgram;
}
