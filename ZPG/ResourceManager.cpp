#include "ResourceManager.h"

#include <stdexcept>

ResourceManager::ResourceManager()
{
}

ResourceManager::~ResourceManager()
{
    for (auto& shader : shaders)
    {
        delete shader.second;
    }
}

void ResourceManager::createShaders()
{
    Shader* vertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/basic.vert");

    Shader* textureVertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/texture.vert");

    Shader* lightVertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/light.vert");

    Shader* clockVertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/clock.vert");

    Shader* skyboxVertexShader =
        new Shader(GL_VERTEX_SHADER, "shaders/skybox.vert");

    Shader* fragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/basic.frag");

    Shader* textureFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/texture.frag");

    Shader* ambientFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/ambient.frag");

    Shader* lambertFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/lambert.frag");

    Shader* phongFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/phong.frag");

    Shader* multiphongFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/multiphong.frag");

    Shader* blinnFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/blinn.frag");

    Shader* kouleFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/koule.frag");

    Shader* blueFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/blue.frag");

    Shader* skyboxFragmentShader =
        new Shader(GL_FRAGMENT_SHADER, "shaders/skybox.frag");


    shaders["normal"] =
        new ShaderProgram(*vertexShader, *fragmentShader);

    shaders["blue"] =
        new ShaderProgram(*clockVertexShader, *blueFragmentShader);

    shaders["ambient"] =
        new ShaderProgram(*lightVertexShader, *ambientFragmentShader);

    shaders["lambert"] =
        new ShaderProgram(*lightVertexShader, *lambertFragmentShader);

    shaders["phong"] =
        new ShaderProgram(*lightVertexShader, *phongFragmentShader);

    shaders["multiphong"] =
        new ShaderProgram(*lightVertexShader, *multiphongFragmentShader);

    shaders["blinn"] =
        new ShaderProgram(*lightVertexShader, *blinnFragmentShader);

    shaders["koule"] =
        new ShaderProgram(*lightVertexShader, *kouleFragmentShader);

    shaders["texture"] =
        new ShaderProgram(*textureVertexShader, *textureFragmentShader);

    shaders["skybox"] =
        new ShaderProgram(*skyboxVertexShader, *skyboxFragmentShader);


    delete vertexShader;
    delete textureVertexShader;
    delete lightVertexShader;
    delete clockVertexShader;
    delete skyboxVertexShader;

    delete fragmentShader;
    delete textureFragmentShader;
    delete ambientFragmentShader;
    delete lambertFragmentShader;
    delete phongFragmentShader;
    delete multiphongFragmentShader;
    delete blinnFragmentShader;
    delete kouleFragmentShader;
    delete blueFragmentShader;
    delete skyboxFragmentShader;
}


ShaderProgram* ResourceManager::getShader(const std::string& name)
{
    auto it = shaders.find(name);

    if (it == shaders.end())
    {
        throw std::runtime_error("Shader not found: " + name);
    }

    return it->second;
}

ModelManager* ResourceManager::getModelManager()
{
    return &modelManager;
}
