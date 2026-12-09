/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Light.hpp
 * Author: Dylan Mwakasekele
 * Description: Defines the PointLight data structure storing world-space position,
 *              RGB emission colour, and default Phong intensity multipliers.
 */

#ifndef LIGHT_H
#define LIGHT_H

#include <glm/glm.hpp>

// Represents an omnidirectional light source (such as the Sun) in world space
struct PointLight {
    // Spatial position and normalised RGB light colour
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f); // Defaults to world origin
    glm::vec3 colour = glm::vec3(1.0f, 1.0f, 1.0f);   // Defaults to white light

    // Default Phong reflection weighting factors
    float ambientStrength = 0.1f;
    float diffuseStrength = 1.0f;
    float specularStrength = 0.5f;
};

#endif
