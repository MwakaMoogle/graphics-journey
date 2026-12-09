/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Camera.hpp
 * Author: Dylan Mwakaskele
 * Description: Implements a free-flight 3D camera with Euler angle (pitch/yaw)
 *              orientation, horizontal-plane keyboard movement, and automatic
 *              target framing for inspecting celestial bodies.
 * References: https://learnopengl.com/Getting-started/Camera
 */

#ifndef CAMERA_H
#define CAMERA_H

#include "glm/ext/vector_float3.hpp"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
    public:
        // Camera spatial attributes
        glm::vec3 position;
        glm::vec3 front;
        glm::vec3 up;
        glm::vec3 right;
        glm::vec3 worldUp;

        // Euler orientation angles (in degrees)
        float yaw;
        float pitch;

        // Camera speed and input sensitivity settings
        float movementSpeed = 8.0f;
        float mouseSensitivity = 0.1f;

        // Constructor: initialises camera position, default orientation looking down -Z,
        // and computes the initial orthonormal basis vectors
        Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 10.0f)): 
            front(glm::vec3(0.0f, 0.0f, -1.0f)), yaw(-90.0f), pitch(0.0f) {
                this->position = position;
                worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
                updateCameraVectors(); 
        };

        // Builds and returns the world-to-view transformation matrix
        glm::mat4 getViewMatrix() {
            return glm::lookAt(position, position + front, up);
        }

        // Translates the camera based on keyboard direction input and frame deltaTime.
        // Projecting front onto the XZ plane (flatFront) keeps forward/backward flight
        // level horizontally regardless of pitch, while worldUp handles vertical elevation.
        void processMovement(int direction, float deltaTime) {
            float velocity = movementSpeed * deltaTime;
            
            glm::vec3 flatFront = glm::normalize(glm::vec3(front.x, 0.0f, front.z));

            if (direction == 0) position += flatFront * velocity; // Forward
            if (direction == 1) position -= flatFront * velocity; // Backward
            if (direction == 2) position -= right * velocity;     // Left
            if (direction == 3) position += right * velocity;     // Right
            if (direction == 4) position += this->worldUp * velocity; // Up
            if (direction == 5) position -= this->worldUp * velocity; // Down
        }

        // Positions the camera at a viewing distance proportional to objectRadius
        // along the reverse view direction so the selected body is cleanly framed
        void goToObject(glm::vec3 objectPosisiton, float objectRadius) {
            float distance = objectRadius * 4.0f;
            position = objectPosisiton - front * distance;
        }

        // Applies scaled cursor offsets to yaw and pitch, clamping pitch to [-89, 89]
        // degrees to prevent lookAt view-matrix inversion at the poles
        void processMouseMovement(float xOffset, float yOffset) {
            xOffset *= mouseSensitivity;
            yOffset *= mouseSensitivity;

            yaw += xOffset;
            pitch += yOffset;

            // Constrain pitch to avoid screen flipping
            if (pitch > 89.0f) pitch = 89.0f;
            if (pitch < -89.0f) pitch = -89.0f;

            updateCameraVectors();
        }

    private:
        // Converts spherical Euler angles (yaw and pitch) into Cartesian front,
        // right, and local up unit vectors
        void updateCameraVectors() {
            glm::vec3 newFront;
            newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
            newFront.y = sin(glm::radians(pitch));
            newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
            front = glm::normalize(newFront);

            // Recalculate orthogonal Right and Up vectors via cross products
            right = glm::normalize(glm::cross(front, worldUp));
            up = glm::normalize(glm::cross(right, front));
        }
};

#endif
