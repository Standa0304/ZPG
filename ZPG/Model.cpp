#include "Model.h"

Model::Model(float* vertices, size_t size, size_t stride)
    : stride(stride),
      instanceVBO(0),
      instanceAttributesConfigured(false),
      instanceDataUploaded(false)
{
    vertexCount = size / sizeof(float) / stride;

    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)0);

    if (stride == 9)
    {
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,stride * sizeof(float), (void*)(3 * sizeof(float)));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE,stride * sizeof(float),(void*)(6 * sizeof(float)) );
    }else if (stride == 8){

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,stride * sizeof(float), (void*)(3 * sizeof(float)));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE,stride * sizeof(float),(void*)(6 * sizeof(float)) );
        
    }
    else{
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(3 * sizeof(float)));
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Model::draw()
{
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);
}

void Model::drawInstanced(const std::vector<glm::mat4>& matrices)
{
    if (matrices.empty())
        return;

    glBindVertexArray(VAO);

    if (instanceVBO == 0)
    {
        glGenBuffers(1, &instanceVBO);
    }

    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);

    if (!instanceDataUploaded)
    {
        glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);

        instanceDataUploaded = true;
    }
    
    if (!instanceAttributesConfigured)
    {
        for (int i = 0; i < 4; i++)
        {
            glEnableVertexAttribArray(3 + i);

            glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(i * sizeof(glm::vec4)));

            glVertexAttribDivisor(3 + i, 1);
        }

        instanceAttributesConfigured = true;
    }

    glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, static_cast<GLsizei>(matrices.size()));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

Model::~Model()
{
    glDeleteBuffers(1, &VBO);

    if (instanceVBO != 0)
    {
        glDeleteBuffers(1, &instanceVBO);
    }

    glDeleteVertexArrays(1, &VAO);
}