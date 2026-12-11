#include "ClassroomScene.h"

#include "../models/orangechair.h"
#include "../models/sm_door.h"
#include "../models/sm_eb408.h"
#include "../models/sm_table.h"
#include "../models/sm_whiteboard.h"
#include "../models/arm_cushion_plates.h"

#include <glm/gtc/matrix_transform.hpp>

ClassroomScene::ClassroomScene(ResourceManager* resources)
    : BaseScene(resources)
{
}

void ClassroomScene::create()
{
    ModelManager& modelManager = *resources->getModelManager();

    ShaderProgram* textureProgram = resources->getShader("texture");

    Texture* chairTexture = new Texture("models/T_OrangeChair_BaseColor.png");
    Texture* doorTexture = new Texture("models/T_door_basecolor.png");
    Texture* tableTexture = new Texture("models/T_Table_BaseColor.png");
    Texture* eb408Texture = new Texture("models/T_EB408.png");
    Texture* whiteboardTexture = new Texture("models/T_Whiteboard_BaseColor.png");
    Texture* chair2Texture = new Texture("models/preview_78361.jpg.png");

    Model* chairModel = modelManager.addModel((float*)orangechair, sizeof(orangechair), 8);

    Model* chair2Model = modelManager.addModel((float*)office_chair_panel_1, sizeof(office_chair_panel_1), 8);

    Model* doorModel = modelManager.addModel((float*)sm_door, sizeof(sm_door), 8);

    Model* tableModel = modelManager.addModel((float*)sm_table, sizeof(sm_table), 8);

    Model* eb408Model = modelManager.addModel((float*)sm_eb408, sizeof(sm_eb408), 8);

    Model* whiteboardModel = modelManager.addModel((float*)sm_whiteboard, sizeof(sm_whiteboard), 8);

    scene.addObject(eb408Model, textureProgram, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), 0.0f, eb408Texture);

    scene.addObject(doorModel, textureProgram, glm::vec3(-2.41f, 0.0f, 7.6f), glm::vec3(1.0f), 0.0f, doorTexture);

    scene.addObject(whiteboardModel, textureProgram, glm::vec3(-3.5f, 0.0f, 3.0f), glm::vec3(1.0f), 0.0f, whiteboardTexture);

    float chairX[] = { 2.9f, 1.3f, -0.3f };

    for (int row = 0; row < 3; row++)
    {
        for (int i = 0; i < 6; i++)
        {
            float x = chairX[row];
            float z = 1.0f + i * 0.8f;

            scene.addObject(chairModel, textureProgram, glm::vec3(x, 0.0f, z), glm::vec3(1.0f), glm::radians(270.0f), chairTexture);
        }
    }

    float tableX[] = { 2.6f, 1.0f, -0.6f };

    for (int row = 0; row < 3; row++)
    {
        for (int i = 0; i < 3; i++)
        {
            float x = tableX[row];
            float z = 1.4f + i * 1.6f;

            scene.addObject(tableModel, textureProgram, glm::vec3(x, 0.0f, z), glm::vec3(1.0f), glm::radians(90.0f), tableTexture);
        }
    }

    scene.addObject(tableModel, textureProgram, glm::vec3(-2.8f, 0.0f, 1.4f), glm::vec3(1.0f), glm::radians(270.0f), tableTexture);

    scene.addObject(chair2Model, textureProgram, glm::vec3(-3.2f, 0.0f, 1.4f), glm::vec3(1.0f), glm::radians(90.0f), chair2Texture);
}
