#ifndef ASTEROIDBELT_H
#define ASTEROIDBELT_H
#include <Model.hpp>

class AsteroidBelt {
    public:
        float rotationAngle = 0.0f;
        float orbitSpeed;
        
        // Construtor 
        AsteroidBelt(const Model& rockModel, unsigned int instanceCount, float radius, float offset, float orbitSpeed, float minScale, float maxScale);
        
        // Destructor
        ~AsteroidBelt();
        
        // Methods
        void update(float dt);
        void draw(const Shader& shader);
    private:
        unsigned int instanceCount;
        unsigned int instanceVBO = 0;
        const Model& rockModel;

        // Methods
        void setUpMatricies(const Model& rockModel, unsigned int instanceCount, float radius, float offset, float orbitSpeed, float minScale, float maxScale);
};

#endif
