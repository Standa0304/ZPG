#include "CompositeTransformation.h"

void CompositeTransformation::addTransformation(Transformation* transformation)
{
    transformations.push_back(transformation);
}

glm::mat4 CompositeTransformation::getMatrix() const
{
    glm::mat4 result(1.0f);

    for (Transformation* transformation : transformations)
    {
        result *= transformation->getMatrix();
    }

    return result;
}