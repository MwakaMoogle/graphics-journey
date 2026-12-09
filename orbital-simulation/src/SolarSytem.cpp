/*
 * AI Use: I used AI to design the power-law scaling model for the solar system,
 *         since a true 1:1 scale would make planets too small to see and cause
 *         depth-buffer precision issues. Real astronomical values (Earth radii
 *         and AU) are compressed via power functions (scaleRadius and scaleOrbit)
 *         to preserve relative proportions while keeping the scene navigable.
 * Resources: https://www.solarsystemscope.com/textures/
 *            https://nssdc.gsfc.nasa.gov/planetary/factsheet/
 */

#include "AsteroidBelt.hpp"
#include "Circle.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/trigonometric.hpp"
#include <SolarSystem.hpp>
#include <cstdio>
#include <utility>

// Asteroid Belts
const float minScale1 = 0.009f;
const float maxScale1 = 0.65f;

// const std::string& name, Sphere* sphere, int parentIndex, glm::vec3 rgb255,
//                   float scale, float shininess, float specularStrength,float orbitalRadius, float orbitalSpeed,
//                   float rotationSpeed, const std::string& texturePath = ""

SolarSystem::SolarSystem(Sphere* sharedSphere, Circle* sharedCircle, const Model& rockModel)
    : sunCorona(sharedSphere),
      earthClouds(sharedSphere),
      venusAtmosphere(sharedSphere),
      asteroidBelt(rockModel, 75000, scaleOrbit(2.70f), 10.0f, 0.04f, minScale1, maxScale1)  {
    // Sun (109.2 Earth radii, 0 AU)
    const glm::vec3 sunColour          = {254, 211, 60};
    const float sunScale               = scaleRadius(109.2f);
    const float sunShininess           = 1.0f;
    const float sunSpecularStrength    = 0.0f;
    const float sunOrbit               = scaleOrbit(0.0f);
    const float sunOrbitSpeed          = 0.0f;
    const float sunRotationSpeed       = 0.1f;
    const float sunTilt                = 0.0f;
    const std::string sunTexPath       = "../assets/textures/8k_sun.jpg";

    // Inner Planets
    const glm::vec3 mercuryColour      = {169, 169, 169};
    const float mercuryScale           = scaleRadius(0.383f);
    const float mercuryShininess       = 8.0f;
    const float mercurySpecularStrength= 0.03f;
    const float mercuryOrbit           = scaleOrbit(0.39f);
    const float mercuryOrbitSpeed      = 0.60f;
    const float mercuryRotationSpeed   = 0.15f;
    const float mercuryTilt            = glm::radians(0.034);
    const std::string mercuryTexPath   = "../assets/textures/8k_mercury.jpg";

    const glm::vec3 venusColour        = {230, 195, 130};
    const float venusScale             = scaleRadius(0.949f);
    const float venusShininess         = 12.0f;
    const float venusSpecularStrength  = 0.10f;
    const float venusOrbit             = scaleOrbit(0.72f);
    const float venusOrbitSpeed        = 0.35f;
    const float venusRotationSpeed     = 0.08f; 
    const float venusTilt              = glm::radians(177.4f);
    const std::string venusTexPath     = "../assets/textures/2k_venus_surface.jpg";    
    const std::string venusCloudsPath  = "../assets/textures/4k_venus_atmosphere.jpg";

    const glm::vec3 earthColour        = {70, 130, 180};
    const glm::vec3 earthAtmosphere   = normaliseRGB(glm::vec3(135,206,235));
    const float earthScale             = scaleRadius(1.000f);
    const float earthShininess         = 64.0f;
    const float earthSpecularStrength  = 0.3f; 
    const float earthOrbit             = scaleOrbit(1.00f);
    const float earthOrbitSpeed        = 0.25f;
    const float earthRotationSpeed     = 1.0f;
    const float earthTilt              = glm::radians(23.4f);
    const std::string earthTexPath     = "../assets/textures/8k_earth_daymap.jpg";
    const std::string earthSpecPath    = "../assets/textures/8k_earth_specular_map.png";
    const std::string earthNightPath   = "../assets/textures/8k_earth_nightmap.jpg";
    const std::string earthCloudsPath  = "../assets/textures/8k_earth_clouds.jpg";

    const glm::vec3 marsColour         = {193, 68, 14};
    const float marsScale              = scaleRadius(0.532f);
    const float marsShininess          = 8.0f;
    const float marsSpecularStrength   = 0.04f;
    const float marsOrbit              = scaleOrbit(1.52f);
    const float marsOrbitSpeed         = 0.18f;
    const float marsRotationSpeed      = 0.95f;
    const float marsTilt               = glm::radians(25.2f);
    const std::string marsTexPath      = "../assets/textures/8k_mars.jpg";

    // Outer Planets
    const glm::vec3 jupiterColour      = {216, 180, 140};
    const float jupiterScale           = scaleRadius(11.21f);
    const float jupiterShininess       = 8.0f;
    const float jupiterSpecularStrength= 0.08f;
    const float jupiterOrbit           = scaleOrbit(5.20f);
    const float jupiterOrbitSpeed      = 0.08f;
    const float jupiterRotationSpeed   = 2.2f;
    const float jupiterTilt            = glm::radians(3.1);
    const std::string jupiterTexPath   = "../assets/textures/8k_jupiter.jpg";

    const glm::vec3 saturnColour       = {235, 210, 155};
    const float saturnScale            = scaleRadius(9.45f);
    const float saturnShininess        = 8.0f;
    const float saturnSpecularStrength = 0.08f;
    const float saturnOrbit            = scaleOrbit(9.58f);
    const float saturnOrbitSpeed       = 0.05f;
    const float saturnRotationSpeed    = 2.0f;
    const float saturnTilt             = glm::radians(26.7f);
    const std::string saturnTexPath    = "../assets/textures/8k_saturn.jpg";

    const glm::vec3 uranusColour       = {155, 215, 230};
    const float uranusScale            = scaleRadius(4.01f);
    const float uranusShininess        = 16.0f;
    const float uranusSpecularStrength = 0.12f;
    const float uranusOrbit            = scaleOrbit(19.20f);
    const float uranusOrbitSpeed       = 0.03f;
    const float uranusRotationSpeed    = 1.4f; 
    const float uranusTilt             = glm::radians(97.8f);
    const std::string uranusTexPath    = "../assets/textures/2k_uranus.jpg";

    const glm::vec3 neptuneColour      = {65, 105, 225};
    const float neptuneScale           = scaleRadius(3.88f);
    const float neptuneShininess       = 16.0f;
    const float neptuneSpecularStrength= 0.12f;
    const float neptuneOrbit           = scaleOrbit(30.05f);
    const float neptuneOrbitSpeed      = 0.02f;
    const float neptuneRotationSpeed   = 1.5f;
    const float neptuneTilt            = glm::radians(28.3f);
    const std::string neptuneTexPath   = "../assets/textures/2k_neptune.jpg";

    // Moon (local orbit around Earth, skips AU scaling)
    const glm::vec3 moonColour         = {180, 180, 180};
    const float moonScale              = scaleRadius(0.273f);
    const float moonShininess          = 4.0f;
    const float moonSpecularStrength   = 0.02f;
    const float moonOrbit              = 3.0f;
    const float moonOrbitSpeed         = 0.80f;
    const float moonRotationSpeed      = 0.80f; 
    const float moonTilt               = glm::radians(6.7f);
    const std::string moonTexPath      = "../assets/textures/8k_moon.jpg";

    
    // 0: Sun (parentIndex = -1, orbits origin)
    addBody("Sun", sharedSphere, -1, sunColour, sunScale, sunShininess, sunSpecularStrength, sunOrbit, sunOrbitSpeed, sunRotationSpeed, sunTilt, sunTexPath);

    // Sun Corona (scales with Sun)
    sunCorona.colour = normaliseRGB({232, 86, 7});
    sunCorona.transform.scale = glm::vec3(sunScale * 1.25f);

    // 1-8: Add the planets orbiting the Sun (parentIndex = 0)
    addBody("Mercury", sharedSphere, 0, mercuryColour, mercuryScale, mercuryShininess, mercurySpecularStrength, mercuryOrbit, mercuryOrbitSpeed, mercuryRotationSpeed, mercuryTilt, mercuryTexPath);
    addBody("Venus",   sharedSphere, 0, venusColour,   venusScale,   venusShininess,   venusSpecularStrength,   venusOrbit,   venusOrbitSpeed,   venusRotationSpeed, venusTilt  , venusTexPath);
    addBody("Earth",   sharedSphere, 0, earthColour,   earthScale,   earthShininess,   earthSpecularStrength,   earthOrbit,   earthOrbitSpeed,   earthRotationSpeed, earthTilt, earthTexPath, earthSpecPath, earthNightPath, earthAtmosphere);
    addBody("Mars",    sharedSphere, 0, marsColour,    marsScale,    marsShininess,    marsSpecularStrength,    marsOrbit,    marsOrbitSpeed,    marsRotationSpeed, marsTilt, marsTexPath);
    addBody("Jupiter", sharedSphere, 0, jupiterColour, jupiterScale, jupiterShininess, jupiterSpecularStrength, jupiterOrbit, jupiterOrbitSpeed, jupiterRotationSpeed, jupiterTilt, jupiterTexPath);
    addBody("Saturn",  sharedSphere, 0, saturnColour,  saturnScale,  saturnShininess,  saturnSpecularStrength,  saturnOrbit,  saturnOrbitSpeed,  saturnRotationSpeed, saturnTilt, saturnTexPath);
    addBody("Uranus",  sharedSphere, 0, uranusColour,  uranusScale,  uranusShininess,  uranusSpecularStrength,  uranusOrbit,  uranusOrbitSpeed,  uranusRotationSpeed, uranusTilt, uranusTexPath);
    addBody("Neptune", sharedSphere, 0, neptuneColour, neptuneScale, neptuneShininess, neptuneSpecularStrength, neptuneOrbit, neptuneOrbitSpeed, neptuneRotationSpeed, neptuneTilt, neptuneTexPath);

    // 9: Moon orbiting Earth (parentIndex = 3)
    addBody("Moon", sharedSphere, 3, moonColour, moonScale, moonShininess, moonSpecularStrength, moonOrbit, moonOrbitSpeed, moonRotationSpeed, moonTilt, moonTexPath);
   
    // Earth's clouds
    earthClouds.colour = glm::vec3(1.0f);
    earthClouds.diffuseTexture.load(earthCloudsPath);
    earthClouds.transform.scale = glm::vec3(earthScale * 1.015f);
    earthClouds.transform.rotation.z = earthTilt;
    earthClouds.orbitalRadius = 0.0f;
    earthClouds.rotationSpeed = 1.15f;

    // Venus's Atmosphere
    venusAtmosphere.colour = normaliseRGB({255, 198, 73});
    venusAtmosphere.diffuseTexture.load(venusCloudsPath);
    venusAtmosphere.transform.scale = glm::vec3(venusScale * 1.017f);
    venusAtmosphere.transform.rotation.z = venusTilt;
    venusAtmosphere.orbitalRadius = 0.0f;
    venusAtmosphere.rotationSpeed = venusRotationSpeed + 0.05f;
    venusAtmosphere.alpha = 0.7f;

    // Jupiter's Ring
    Ring jupiterRing;
    jupiterRing.geometry = sharedCircle;
    jupiterRing.transform.scale = glm::vec3(jupiterScale);
    jupiterRing.transform.rotation.z = jupiterTilt;
    jupiterRing.texture.load("../assets/textures/jupiter_rings_texture_by_adamirman2810_df1u0cm.png", false, true);
    jupiterRing.parentIndex = 5;
    jupiterRing.alpha = 0.03;
    rings.push_back(std::move(jupiterRing));

    // Saturn's Ring
    Ring saturnRing;
    saturnRing.geometry = sharedCircle;
    saturnRing.transform.scale = glm::vec3(saturnScale);
    saturnRing.transform.rotation.z = saturnTilt;
    saturnRing.texture.load("../assets/textures/2k_saturn_ring_alpha.png", false, true);
    saturnRing.parentIndex = 6;
    rings.push_back(std::move(saturnRing));

    // Uranus's Ring
    Ring uranusRing;
    uranusRing.geometry = sharedCircle;
    uranusRing.transform.scale = glm::vec3(uranusScale);
    uranusRing.transform.rotation.z = uranusTilt;
    uranusRing.texture.load("../assets/textures/uranus_rings_texture_by_adamirman2810_df0m5by.png", false, true);
    uranusRing.parentIndex = 7;
    rings.push_back(std::move(uranusRing));

    // Neptune's Ring
    Ring neptuneRing;
    neptuneRing.geometry = sharedCircle;
    neptuneRing.transform.scale = glm::vec3(neptuneScale);
    neptuneRing.transform.rotation.z = neptuneTilt;
    neptuneRing.texture.load("../assets/textures/neptune_ring_1d.png", false, true);
    neptuneRing.parentIndex = 8;
    rings.push_back(std::move(neptuneRing));
}

// Adds the body's attributes to the bodies vector
void SolarSystem::addBody(const std::string &name, Sphere *sphere, int parentIndex, glm::vec3 rgb255,
                          float scale, float shininess, float specularStrength, float orbitalRadius, float orbitalSpeed,
                          float rotationSpeed, float tilt, const std::string& texturePath,
                          const std::string& specPath, const std::string& nightPath, glm::vec3 atmosphere) {
    Planet p(sphere);
    p.colour = normaliseRGB(rgb255);
    p.transform.scale = glm::vec3(scale);
    p.shininess = shininess;
    p.specularStrength = specularStrength;
    p.orbitalRadius = orbitalRadius;
    p.orbitalSpeed = orbitalSpeed;
    p.rotationSpeed = rotationSpeed;
    p.transform.rotation.z = tilt;
    if (!texturePath.empty()) {
        p.diffuseTexture.load(texturePath);
    }
    if (!specPath.empty()) {
        p.specularMap.load(specPath);
    }
    if (!nightPath.empty()) {
        p.nightMap.load(nightPath);
    }
    if (atmosphere != glm::vec3(0.0f)) {
        p.atmosphereColour = atmosphere; 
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
    earthClouds.update(scaledDelta, getBodyPosition("Earth"));
    venusAtmosphere.update(scaledDelta, getBodyPosition("Venus"));
    for (auto& ring : rings) {
        ring.transform.position = bodies[ring.parentIndex].planet.transform.position;
    }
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
    
    
    for (const auto& ring : rings) {
        glm::mat4 model = ring.transform.getModelMatrix();
        glm::vec3 colour = ring.colour; 
        float alpha = ring.alpha;
        ringShader.setMat4("model", model);
        ringShader.setVec3("objectColour", colour);
        ringShader.setFloat("alpha", alpha);
        if (ring.texture.isLoaded()) {
            ring.texture.bind();
            ringShader.setBool("useTexture", true);
            ringShader.setInt("diffuseMap",  0);
        } else {
            ringShader.setBool("useTexture", false);
        }
        ring.geometry->draw();
    }
}

void SolarSystem::drawAsteroidBelt(Shader &asteroidShader) {
    asteroidShader.setFloat("shininess", 4.0f);
    asteroidShader.setVec3("objectColour", glm::vec3(1.0f));
    asteroidShader.setFloat("specularStrength", 0.03f);
    asteroidBelt.draw(asteroidShader); 
}

void SolarSystem::drawOrbitalLine(Shader &orbitalShader) {
    for (size_t i = 1; i < bodies.size(); i++) {
        glm::vec3 centre = (bodies[i].parentIndex >= 0)
            ? bodies[bodies[i].parentIndex].planet.transform.position
            : glm::vec3(0.0f);

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, centre);
        model = glm::scale(model, glm::vec3(bodies[i].planet.orbitalRadius));

        orbitalShader.setMat4("model", model);
        orbitalShader.setVec4("objectColour", glm::vec4(0.6f, 0.7f, 0.9f, 0.25f));
        orbitLine.draw();
    }
}

void SolarSystem::drawEarthClourds(Shader& cloudShader) {
    earthClouds.draw(cloudShader); 
}

void SolarSystem::drawVenusAtmosphere(Shader& venusShader) {
    venusAtmosphere.draw(venusShader);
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

glm::vec3 SolarSystem::getBodyScale(const std::string &name) const {
    for (const auto& entry : bodies) {
        if (entry.name == name) {
            return entry.planet.transform.scale;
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
