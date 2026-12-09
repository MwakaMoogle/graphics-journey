/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Circle.cpp
 * Author: Dylan Mwakasekele
 * Description: Procedurally generates a flat annulus (ring) mesh using a
 *              triangle strip with radial UV mapping for planetary rings.
 * References: https://stackoverflow.com/questions/5094992/c-drawing-a-2d-disk-in-opengl
 */

#include <Circle.hpp>
#include <glad/glad.h>
#include <vector>
#include <cmath>

// Builds an annulus mesh on the XZ plane between innerRadius and outerRadius
Circle::Circle(unsigned int segmants, float innerRadius, float outerRadius) {
    std::vector<float> verticies;
    std::vector<unsigned int> indicies;
    const float PI = 3.14159265359f;

    // Generate inner and outer ring vertex pairs around 360 degrees.
    // U maps radially from inner edge (0.0) to outer edge (1.0) so 1D ring textures stretch across the ring width.
    for (unsigned int i = 0; i <= segmants; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(segmants);
        float theta = t * 2.0f * PI;
        float costT = std::cos(theta);
        float sinT = std::sin(theta);

        // --- Inner Vertex ---
        // Position (Location 0)
        verticies.push_back(innerRadius * costT);
        verticies.push_back(0.0f);
        verticies.push_back(innerRadius * sinT);

        // Colour (Location 1)
        verticies.push_back(0.8f);
        verticies.push_back(0.8f);
        verticies.push_back(0.8f);
        verticies.push_back(1.0f);

        // Normal (Location 2)
        verticies.push_back(0.0f);
        verticies.push_back(1.0f);
        verticies.push_back(0.0f);

        // Texture Coordinates (Location 3)
        verticies.push_back(0.0f);
        verticies.push_back(t);
        
        // --- Outer Vertex ---
        // Position (Location 0)
        verticies.push_back(outerRadius * costT);
        verticies.push_back(0.0f);
        verticies.push_back(outerRadius * sinT);

        // Colour (Location 1)
        verticies.push_back(0.8f);
        verticies.push_back(0.8f);
        verticies.push_back(0.8f);
        verticies.push_back(1.0f);

        // Normal (Location 2)
        verticies.push_back(0.0f);
        verticies.push_back(1.0f);
        verticies.push_back(0.0f);

        // Texture Coordinates (Location 3)
        verticies.push_back(1.0f);
        verticies.push_back(t);
    }

    for (unsigned int i = 0; i < (segmants + 1) * 2; ++i) {
        indicies.push_back(i);
    }

    this->indexCount = indicies.size();

    // Create and populate VAO, VBO, and EBO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, verticies.size() * sizeof(float), verticies.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicies.size() * sizeof(unsigned int), indicies.data(), GL_STATIC_DRAW);

    int stride = 12 * sizeof(float);

    // Attribute 0: Position (3 floats)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // Attribute 1: Vertex Colour (4 floats)
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Attribute 2: Normal Vector (3 floats)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(7 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Attribute 3: Texture Coordinates (2 floats)
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(10 * sizeof(float)));
    glEnableVertexAttribArray(3);
    
    glBindVertexArray(0);
}

// Binds the ring VAO and renders the annulus as a continuous triangle strip
void Circle::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLE_STRIP, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
