/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Planet.cpp
 * Author: Dylan Mwakasekele
 * Description: Represents an individual celestial body or atmospheric shell,
 *              managing multi-texture material bindings and parametric circular motion.
 */

#include <Shader.hpp>
#include <Sphere.hpp>
#include <Planet.hpp>

// Constructor: binds a shared procedural Sphere geometry to this celestial body
Planet::Planet(Sphere* sP) {
    sphere = sP;
};

// Uploads model matrix and material uniforms, binds active diffuse/specular/night textures
// to texture units 0, 1, and 2, and renders the sphere mesh
void Planet::draw(const Shader& shader) const {
    glm::mat4 model = transform.getModelMatrix();
    shader.setMat4("model", model);
    shader.setVec3("objectColour", this->colour);
    shader.setFloat("shininess", this->shininess);
    shader.setFloat("specularStrength", this->specularStrength);
    shader.setVec3("atmosphereColour", this->atmosphereColour);
    shader.setFloat("alpha", this->alpha);

    // Bind diffuse map to unit 0 (or fall back to flat objectColour)
    if (diffuseTexture.isLoaded()) {
        diffuseTexture.bind();
        shader.setBool("useTexture", true);
        shader.setInt("diffuseMap", 0);
    } else {
        shader.setBool("useTexture", false);
    }

    // Bind specular mask to unit 1 if present
    if (specularMap.isLoaded()) {
        specularMap.bind(1);
        shader.setBool("useSpecularMap", true);
        shader.setInt("specularMap", 1);
    } else {
        shader.setBool("useSpecularMap", false);
    }

    // Bind night-side city lights texture to unit 2 if present
    if (nightMap.isLoaded()) {
        nightMap.bind(2);
        shader.setBool("useNightMap", true);
        shader.setInt("nightMap", 2);
    } else {
        shader.setBool("useNightMap", false);
    }

    sphere->draw();
};

// Advances axial rotation and updates circular orbital coordinates around centrePoint
void Planet::update(float deltaTime, glm::vec3 centrePoint) {
    // Axial spin
    transform.rotation.y += rotationSpeed * deltaTime;

    if (orbitalSpeed > 0.0f) {
        orbitalAngle += orbitalSpeed * deltaTime;
    
        // Parametric unit-circle mapping on the XZ orbital plane
        transform.position.x = centrePoint.x + (std::cos(orbitalAngle) * orbitalRadius);
        transform.position.z = centrePoint.z + (std::sin(orbitalAngle) * orbitalRadius);

        // Keep Y aligned with parent body's orbital plane
        transform.position.y = centrePoint.y;
    } else {
        transform.position = centrePoint;
    }
};
