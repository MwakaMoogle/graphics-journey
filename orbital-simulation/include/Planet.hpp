#ifndef PLANET_H
#define PLANET_H

#include <Transform.hpp>
#include <Sphere.hpp>
#include <Shader.hpp>
#include <Texture.hpp>

class Planet {
    public:
        Transform transform;
        Texture diffuseTexture;
        Texture specularMap; // Optional
        Texture nightMap;    // Optional
        glm::vec3 colour = glm::vec3(1.0f); // Default to white
        glm::vec3 atmosphereColour = glm::vec3(0.0f);
        float shininess = 32.0f; // Defualt
        float specularStrength = 0.5f;
        float rotationSpeed;
        float orbitalAngle;
        float orbitalRadius;
        float orbitalSpeed;
        float alpha = 1.0f;

        // Constructor
        Planet(Sphere* sP);

        // Mathods
        void draw(const Shader& shader) const;
        void update(float deltaTime, glm::vec3 centrePoint);

    private:
        Sphere* sphere;
};

#endif
