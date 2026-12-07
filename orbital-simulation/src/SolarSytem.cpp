/*
 * AI Use: I used AI to design the power-law scaling model for the solar system,
 *         since a true 1:1 scale would make planets too small to see and cause
 *         depth-buffer precision issues. Real astronomical values (Earth radii
 *         and AU) are compressed via power functions (scaleRadius and scaleOrbit)
 *         to preserve relative proportions while keeping the scene navigable.
 * Resources: https://www.solarsystemscope.com/textures/
 */

#include "AsteroidBelt.hpp"
#include "Circle.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include <SolarSystem.hpp>
#include <cstdio>
#include <utility>


// Asteroid Belts
const float minScale1 = 0.0075f;
const float maxScale1 = 0.2f;

SolarSystem::SolarSystem(Sphere* sharedSphere, Circle* sharedCircle, const Model& rockModel) : sunCorona(sharedSphere), asteroidBelt(rockModel, 30000, scaleOrbit(2.70f), 10.0f, 0.04f, minScale1, maxScale1)  {

    // Sun (109.2 Earth radii, 0 AU)
    const float sunScale      = scaleRadius(109.2f);
    const float sunOrbit      = scaleOrbit(0.0f);

    // Inner Planets
    const float mercuryScale  = scaleRadius(0.383f);
    const float mercuryOrbit  = scaleOrbit(0.39f);

    const float venusScale    = scaleRadius(0.949f);
    const float venusOrbit    = scaleOrbit(0.72f);

    const float earthScale    = scaleRadius(1.000f);
    const float earthOrbit    = scaleOrbit(1.00f);

    const float marsScale     = scaleRadius(0.532f);
    const float marsOrbit     = scaleOrbit(1.52f);

    // Outer Planets
    const float jupiterScale  = scaleRadius(11.21f);
    const float jupiterOrbit  = scaleOrbit(5.20f);

    const float saturnScale   = scaleRadius(9.45f);
    const float saturnOrbit   = scaleOrbit(9.58f);

    const float uranusScale   = scaleRadius(4.01f);
    const float uranusOrbit   = scaleOrbit(19.20f);

    const float neptuneScale  = scaleRadius(3.88f);
    const float neptuneOrbit  = scaleOrbit(30.05f);

    // Moon (local orbit around Earth, skips AU scaling)
    const float moonScale     = scaleRadius(0.273f);
    const float moonOrbit     = 3.0f;
    

    
    // 0: Sun (parentIndex = -1, orbits origin)
    addBody("Sun", sharedSphere, -1, {254, 211, 60}, sunScale, 0.0f, sunOrbit, 0.0f, 0.15f, "../assets/textures/2k_sun.jpg");

    // Sun Corona (scales with Sun)
    sunCorona.colour = normaliseRGB({232, 86, 7});
    sunCorona.transform.scale = glm::vec3(sunScale * 1.25f);

    // 1-8:  Add the the planets orbiting the Sun (parentIndex = 0)
    addBody("Mercury", sharedSphere, 0, {169, 169, 169}, mercuryScale, 8.0f, mercuryOrbit, 1.6f, 0.1f, "../assets/textures/2k_mercury.jpg");
    addBody("Venus", sharedSphere, 0, {227, 187, 118}, venusScale, 16.0f, venusOrbit, 1.15f, -0.08f, "../assets/textures/2k_venus_atmosphere.jpg");
    addBody("Earth", sharedSphere, 0, {40, 122, 184}, earthScale, 64.0f, earthOrbit, 0.8f, 1.6f, "../assets/textures/2k_earth_daymap.jpg");
    addBody("Mars", sharedSphere, 0, {193, 68, 14}, marsScale, 12.0f, marsOrbit, 0.6f, 0.95f, "../assets/textures/2k_mars.jpg");
    addBody("Jupiter", sharedSphere, 0, {216, 202, 157}, jupiterScale, 16.0f, jupiterOrbit, 0.35f, 2.2f, "../assets/textures/2k_jupiter.jpg");
    addBody("Saturn", sharedSphere, 0, {234, 214, 184}, saturnScale, 16.0f, saturnOrbit, 0.25f, 2.0f, "../assets/textures/2k_saturn.jpg");
    addBody("Uranus", sharedSphere, 0, {175, 221, 229}, uranusScale, 32.0f, uranusOrbit, 0.18f, -1.4f, "../assets/textures/2k_uranus.jpg");
    addBody("Neptune", sharedSphere, 0, {63, 84, 186}, neptuneScale, 32.0f, neptuneOrbit, 0.14f, 1.5f, "../assets/textures/2k_neptune.jpg");
    
    // 9:  Moon orbiting Eath (parentIndex = 3)
    addBody("Moon", sharedSphere, 3, {207, 234, 233}, moonScale, 4.0f, moonOrbit, 2.5f, 1.0f, "../assets/textures/2k_moon.jpg");

    // Saturn's Ring
    saturnRing.geometry = sharedCircle;
    saturnRing.transform.scale = glm::vec3(saturnScale);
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
    asteroidShader.setFloat("specularStrength", 0.05f);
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

float SolarSystem::scaleRadius(float earthRadii) {
    return std::pow(earthRadii, 0.6f);
}

float SolarSystem::scaleOrbit(float au) {
    if (au <= 0.0f) return 0.0f;
    return 18.0f + 28.0f * std::pow(au, 0.65f);
}
