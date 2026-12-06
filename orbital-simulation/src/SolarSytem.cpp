/*
 * AI Use: I used AI to come up with the scale to use for the solar system. As having a
 *         realistic scale would make everything to small for the screen.I took the values
 *         it gave me for the Planet's attributes created each body matching them. It uses
 *         compressed logarithmic scalling.
 * Resources: https://www.solarsystemscope.com/textures/
 */

#include "AsteroidBelt.hpp"
#include "Circle.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include <SolarSystem.hpp>
#include <cstdio>
#include <utility>

SolarSystem::SolarSystem(Sphere* sharedSphere, Circle* sharedCircle, const Model& rockModel) : sunCorona(sharedSphere), asteroidBelt(rockModel, 3000, 23.75f, 2.5f, 0.05f)  {
    
    // 0: Sun (parentIndex = -1, orbits origin)
    addBody("Sun", sharedSphere, -1, {254, 211, 60}, 4.0f, 0.0f, 0.0f, 0.0f, 0.15f, "../assets/textures/2k_sun.jpg");

    // Sun Corona (scales with Sun)
    sunCorona.colour = normaliseRGB({232, 86, 7});
    sunCorona.transform.scale = glm::vec3(4.0f * 1.25);

    // 1-8:  Add the the planets orbiting the Sun (parentIndex = 0)
    addBody("Mercury", sharedSphere, 0, {169, 169, 169}, 0.38f, 8.0f, 7.0f, 1.6f, 0.1f, "../assets/textures/2k_mercury.jpg");
    addBody("Venus", sharedSphere, 0, {227, 187, 118}, 0.95f, 16.0f, 10.0f, 1.15f, -0.08f, "../assets/textures/2k_venus_atmosphere.jpg");
    addBody("Earth", sharedSphere, 0, {40, 122, 184}, 1.0f, 64.0f, 14.0f, 0.8f, 1.6f, "../assets/textures/2k_earth_daymap.jpg");
    addBody("Mars", sharedSphere, 0, {193, 68, 14}, 0.53f, 12.0f, 18.5f, 0.6f, 0.95f, "../assets/textures/2k_mars.jpg");
    addBody("Jupiter", sharedSphere, 0, {216, 202, 157}, 2.6f, 16.0f, 29.0f, 0.35f, 2.2f, "../assets/textures/2k_jupiter.jpg");
    addBody("Saturn", sharedSphere, 0, {234, 214, 184}, 2.2f, 16.0f, 39.0f, 0.25f, 2.0f, "../assets/textures/2k_saturn.jpg");
    addBody("Uranus", sharedSphere, 0, {175, 221, 229}, 1.45f, 32.0f, 48.0f, 0.18f, -1.4f, "../assets/textures/2k_uranus.jpg");
    addBody("Neptune", sharedSphere, 0, {63, 84, 186}, 1.4f, 32.0f, 56.0f, 0.14f, 1.5f, "../assets/textures/2k_neptune.jpg");
    
    // 9:  Moon orbiting Eath (parentIndex = 3)
    addBody("Moon", sharedSphere, 3, {207, 234, 233}, 0.27f, 4.0f, 2.2f, 2.5f, 1.0f, "../assets/textures/2k_moon.jpg");

    // Saturn's Ring
    saturnRing.geometry = sharedCircle;
    saturnRing.transform.scale = glm::vec3(2.2f);
    saturnRing.transform.rotation.z = 26.f;
    saturnRing.texture.load("../assets/textures/2k_saturn_ring_alpha.png", false, true);
    saturnRing.parentIndex = 6;
}

// Adds the body's attributes to the bodies vector
void SolarSystem::addBody(const std::string &name, Sphere *sphere, int parentIndex, glm::vec3 rgb255,
                          float scale, float shininess, float orbitalRadius, float orbitalSpeed,
                          float rotationSpeed, const std::string& texturePath) {
    Planet p(sphere);
    p.colour = normaliseRGB(rgb255);
    p.transform.scale = glm::vec3(scale);
    p.shininess = shininess;
    p.orbitalRadius = orbitalRadius;
    p.orbitalSpeed = orbitalSpeed;
    p.rotationSpeed = rotationSpeed;
    if (!texturePath.empty()) {
        p.diffuseTexture.load(texturePath);
    }
    
    bodies.push_back({name, std::move(p), parentIndex});
}

// Updates the whole solarsytem on the screen 
void SolarSystem::update(float scaledDelta) {
    for (auto& entry : bodies) {
        glm::vec3 parentPos = (entry.parentIndex >= 0) 
        ? bodies[entry.parentIndex].planet.transform.position 
        : glm::vec3(0.0f);
        entry.planet.update(scaledDelta, parentPos);
    }
    sunCorona.update(scaledDelta, getSunPosition());
    saturnRing.transform.position = bodies[saturnRing.parentIndex].planet.transform.position;
    asteroidBelt.update(scaledDelta);
}

// Draw the Sun
void SolarSystem::drawSun(Shader &starShader) {
    if (!bodies.empty()) {
        bodies[0].planet.draw(starShader);
    }
}

// Draws the Planets
void SolarSystem::drawPlanets(Shader &phongShader) {
    for (size_t i = 1; i < bodies.size(); ++i) {
        bodies[i].planet.draw(phongShader);
    }
}

// Draws the Corona
void SolarSystem::drawCorona(Shader &coronaShader) {
    sunCorona.draw(coronaShader);
}

void SolarSystem::drawRing(Shader &ringShader) {
    // uniform vec3 objectColour;
    // uniform sampler2D diffuseMap;
    // uniform bool useTexture;
    
    glm::mat4 model = saturnRing.transform.getModelMatrix(); 
    ringShader.setMat4("model", model);
    ringShader.setVec3("objectColour", saturnRing.colour);
    if (saturnRing.texture.isLoaded()) {
        saturnRing.texture.bind();
        ringShader.setBool("useTexture", true);
        ringShader.setInt("diffuseMap", 0);
    } else {
        ringShader.setBool("useTexture", false);
    }
 
    saturnRing.geometry->draw();
}

void SolarSystem::drawAsteroidBelt(Shader &asteroidShader) {
    asteroidShader.setFloat("shininess", 4.0f);
    asteroidShader.setVec3("objectColour", glm::vec3(1.0f));
    asteroidBelt.draw(asteroidShader); 
}

// Gets the suns posisiton
glm::vec3 SolarSystem::getSunPosition() const {
    return bodies.empty() ? glm::vec3(0.0f) : bodies[0].planet.transform.position;
}

// Gets the position of a specified body
glm::vec3 SolarSystem::getBodyPosition(const std::string &name) const {
    for (const auto& entry : bodies) {
        if (entry.name == name) {
            return entry.planet.transform.position;
        }
    }
    return glm::vec3(0.0f);
}

glm::vec3 SolarSystem::normaliseRGB(glm::vec3 rgb) {
    return rgb / 255.0f;
}

