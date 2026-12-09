/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Sphere.cpp
 * Author: Dylan Mwakasekele
 * Description: Procedurally generates a UV-mapped unit sphere mesh using
 *              spherical-to-Cartesian coordinates and an alternating-row
 *              triangle strip index buffer.
 * References: https://learnopengl.com/PBR/Theory (UV sphere strip indexing)
 */

#include <Sphere.hpp>
#include <glad/glad.h>
#include <vector>
#include <cmath>

/* 
 * Constructor:
 * Generates the vertices, normals, UVs, and triangle-strip indices for a unit
 * sphere of resolution (xSegments x ySegments) and uploads them to the GPU.
 */
Sphere::Sphere(unsigned int xSegments, unsigned int ySegments) {
    std::vector<float> verticies;
    std::vector<unsigned int> indicies;
    const float PI = 3.14159265359f;

    // Generate Vertices, Colours, Normals, and UVs
    for (unsigned int x = 0; x <= xSegments; ++x) {
        for (unsigned int y = 0; y <= ySegments; ++y) {
            float xSegment = (float)x / (float)xSegments;
            float ySegment = (float)y / (float)ySegments;

            /*
             * Spherical coordinates to Cartesian conversion:
             * Generates a unit sphere (Radius = 1.0) with Y-up orientation.
             * 1. The Angles:
             *    - Longitude (theta): xSegment * 2.0 * PI
             *      (Sweeps full 360 degrees / 2-Pi around the vertical axis)
             *    - Latitude (phi): ySegment * PI
             *      (Sweeps 180 degrees / Pi from the North to South pole)
             *
             * 2. The Cartesian Mapping (X, Y, Z):
             *    - Y = cos(phi)
             *      Calculates the vertical height based purely on the latitude.
             *    - X = cos(theta) * sin(phi)
             *    - Z = sin(theta) * sin(phi)
             *      The sin(phi) component determines the radius of the horizontal slice 
             *      at the current latitude. The cos(theta) and sin(theta) components 
             *      use that slice radius to plot the circle on the X/Z plane.
             */
            float xPos = std::cos(xSegment * 2.0f * PI) * std::sin(ySegment * PI);
            float yPos = std::cos(ySegment * PI);
            float zPos = std::sin(xSegment * 2.0f * PI) * std::sin(ySegment * PI);

            // Negate U so equirectangular planetary textures map east-to-west without mirroring
            float u = -xSegment;
            float v = ySegment;

            // Position (Location 0)
            verticies.push_back(xPos);
            verticies.push_back(yPos);
            verticies.push_back(zPos);

            // Colour (Location 1) - Default neutral grey/white
            verticies.push_back(0.8f);
            verticies.push_back(0.8f);
            verticies.push_back(0.8f);
            verticies.push_back(0.1F);

            // Normal (Location 2) - For a unit sphere at the origin, the position is the normal
            verticies.push_back(xPos);
            verticies.push_back(yPos);
            verticies.push_back(zPos);

            // Texture Coordinates (Location 3) 
            verticies.push_back(u);
            verticies.push_back(v);
        }
    }

    // Generate alternating-row (zigzag) indices so the entire sphere can be drawn
    // as a single continuous GL_TRIANGLE_STRIP without breaking winding order
    bool oddRow = false;
    for (unsigned int y = 0; y < ySegments; ++y) {
        if (!oddRow) {
            for (unsigned int x = 0; x <= xSegments; ++x) {
                indicies.push_back(y * (xSegments + 1) + x);
                indicies.push_back((y + 1) * (xSegments + 1) + x);
            }
        } else {
            for (int x = xSegments; x >= 0; --x) {
                indicies.push_back((y + 1) * (xSegments + 1) + x);
                indicies.push_back(y * (xSegments + 1) + x);
            }
        }
        oddRow = !oddRow;
    }

    // Save the index count for draw calls
    this->indexCount = indicies.size();

    // Generate and bind GPU buffers
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glad_glBindVertexArray(VAO);

    // Push vertex data to VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, verticies.size() * sizeof(float), &verticies[0], GL_STATIC_DRAW);

    // Push index data to EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicies.size() * sizeof(unsigned int), &indicies[0], GL_STATIC_DRAW);

    /*
     * Configure the Vertex Layout:
     * Tells the GPU how to interpret the interleaved float buffer.
     * Since there are 12 floats pushed per vertex (3 pos + 4 col + 3 norm + 2 texture coords),
     * the stride is 12 * sizeof(float) = 48 bytes.
     */
    int stride = 12 * sizeof(float); // 48 bytes
    
    // Attribute 0: Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // Attribute 1: Colour
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Attribute 2: Normal
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(7 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Attribute 3: Texture Coordinates
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(10 * sizeof(float)));
    glEnableVertexAttribArray(3);

    // Unbind VAO to prevent accidental modification
    glBindVertexArray(0);
}

// Binds the sphere VAO and renders the geometry using its triangle-strip EBO
void Sphere::draw() const {
    // Bind the sphere's specific Vertex Array Object
    glBindVertexArray(VAO);
    
    // Draw the geometry using the Element Buffer Object's indices
    glDrawElements(GL_TRIANGLE_STRIP, indexCount, GL_UNSIGNED_INT, 0);

    // Unbind VAO
    glBindVertexArray(0);
}
