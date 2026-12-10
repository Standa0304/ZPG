    #pragma once

    #include "Transformation.h"
    #include <vector>

    class CompositeTransformation : public Transformation
    {
    private:
        std::vector<Transformation*> transformations;

    public:
        void addTransformation(Transformation* transformation);
        ~CompositeTransformation();
        glm::mat4 getMatrix() const override;
    };