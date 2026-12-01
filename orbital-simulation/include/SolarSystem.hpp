/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: SolarSystem.hpp 
 * Description: Class to initialise a solar system. Being able to add many celestiul bodies
 *              to the system. Takes care of all the drawing to the screen and updating for
 *              attributes for each frame.

 */



#pragma once
#ifndef SOLARSYSTEM_H
#define SOLARSYSTEM_H

#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <Sphere.hpp>
#include <Planet.hpp>
#include <Shader.hpp>

struct BodyEntry {
    std::string name;
    Planet planet;
    int parentIndex; // -1 for Sun (origin), otherwise index in bodies vector
};

class SolarSystem {
    public:
        // Constructor
        SolarSystem(Sphere* sharedSphere);
        
        // Methods
        void update(float scaledDelta);
        void drawSun(Shader& starShader);
        void drawPlanets(Shader& phongShader);
        void drawCorona(Shader& coronaShader);

        glm::vec3 getSunPosition() const;
        glm::vec3 getBodyPosition(const std::string& name) const;

    private:
        std::vector<BodyEntry> bodies;
        Planet sunCorona;

        void addBody(const std::string& name, Sphere* sphere, int parentIndex, glm::vec3 rgb255,
                     float scale, float shininess, float orbitalRadius, float orbitalSpeed,
                     float rotationSpeed, const std::string& texturePath = "");
        static glm::vec3 normaliseRGB(glm::vec3 rgb);
};

#endif 
