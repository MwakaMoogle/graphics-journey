/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: SolarSystem.hpp 
 * Description: Class to initialise a solar system. Being able to add many celestiul bodies
 *              to the system. Takes care of all the drawing to the screen and updating for
 *              attributes for each frame.

 */
#pragma once

#include "AsteroidBelt.hpp"
#ifndef SOLARSYSTEM_H
#define SOLARSYSTEM_H

#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <Sphere.hpp>
#include <Planet.hpp>
#include <Shader.hpp>
#include <Circle.hpp>
#include <Transform.hpp>
#include <OrbitLine.hpp>

struct BodyEntry {
    std::string name;
    Planet planet;
    int parentIndex; // -1 for Sun (origin), otherwise index in bodies vector
};

struct Ring {
    Circle* geometry;
    glm::vec3 colour = glm::vec3(1.0f);
    float alpha = 0.0f;
    Transform transform;
    Texture texture;
    int parentIndex;
};

class SolarSystem {
    public:
        // Constructor
        SolarSystem(Sphere* sharedSphere, Circle* sharederRing, const Model& rockModel);
        
        // Methods
        void update(float scaledDelta);
        void drawSun(Shader& starShader);
        void drawPlanets(Shader& phongShader);
        void drawCorona(Shader& coronaShader);
        void drawEarthClourds(Shader& cloudShader);
        void drawVenusAtmosphere(Shader& venusShader);
        void drawRing(Shader& ringShader);
        void drawAsteroidBelt(Shader& asteroidShader);
        void drawOrbitalLine(Shader& orbitalShader);

        glm::vec3 getSunPosition() const;
        glm::vec3 getBodyPosition(const std::string& name) const;
        glm::vec3 getBodyScale(const std::string& name) const;

    private:
        std::vector<BodyEntry> bodies;
        Planet sunCorona;
        Planet earthClouds;
        Planet venusAtmosphere;
        std::vector<Ring> rings;
        AsteroidBelt asteroidBelt;
        OrbitLine orbitLine;
        
        // Methods
        void addBody(const std::string& name, Sphere* sphere, int parentIndex, glm::vec3 rgb255,
                     float scale, float shininess, float specularStrength,float orbitalRadius, float orbitalSpeed,
                     float rotationSpeed, float tilt, const std::string& texturePath = "", const std::string& specPath = "",
                     const std::string& nightPath = "", glm::vec3 atmosphere = glm::vec3(0.0f));
        static glm::vec3 normaliseRGB(glm::vec3 rgb);
        static float scaleRadius(float earthRadii);
        static float scaleOrbit(float au);
};

#endif 
