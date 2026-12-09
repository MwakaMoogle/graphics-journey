/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Transform.hpp
 * Author: Dylan Mwakasekele
 * Description: Encapsulates 3D spatial transformation state (position, Euler
 *              rotation, and scale) and constructs the composite model matrix.
 */

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "glm/ext/matrix_transform.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Represents an object's local-to-world spatial transform
struct Transform {
    // Spatial transform components
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 rotation = glm::vec3(0.0f, 0.0f, 0.0f); // Euler angles in radians (X, Y, Z)
    glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f);

    // Constructs the composite 4x4 model matrix (T * Rz * Rx * Ry * S).
    // Matrix multiplications apply right-to-left to vertices: the mesh is scaled first,
    // rotated around Y (axial spin) before Z (axial obliquity/tilt), and translated last.
    glm::mat4 getModelMatrix() const {
        glm::mat4 model = glm::mat4(1.0f); // Identity matrix
        
        // Apply world-space translation
        model = glm::translate(model, position);

        // Apply Euler rotations (Z-axis axial tilt applied over Y-axis planetary spin)
        model = glm::rotate(model, rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::rotate(model, rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));

        // Apply non-uniform/uniform local scaling
        model = glm::scale(model, scale);

        return model;
    }
};

#endif
