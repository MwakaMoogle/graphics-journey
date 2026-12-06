#include <Circle.hpp>
#include <glad/glad.h>
#include <vector>
#include <cmath>

// https://stackoverflow.com/questions/5094992/c-drawing-a-2d-disk-in-opengl
Circle::Circle(unsigned int segmants, float innerRadius, float outerRadius) {
    std::vector<float> verticies;
    std::vector<unsigned int> indicies;
    const float PI = 3.14159265359f;

    // Generate the vertices and indicies
    for (unsigned int i = 0; i <= segmants; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(segmants);
        float theta = t * 2.0f * PI;
        float costT = std::cos(theta);
        float sinT = std::sin(theta);

        // --Inner Vertex ---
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

        // Texture (Location 3)
        verticies.push_back(1.0f);
        verticies.push_back(t);
    }

    for (unsigned int i = 0; i < (segmants + 1) * 2; ++i) {
        indicies.push_back(i);
    }

    this->indexCount = indicies.size();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, verticies.size() * sizeof(float), verticies.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicies.size() * sizeof(unsigned int), indicies.data(), GL_STATIC_DRAW);

    int stride = 12 * sizeof(float);

    // Attrbute 0: Position 
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // Attrbute 1: Position 
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Attrbute 2: Position 
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(7 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Attrbute 3: Position 
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(10 *sizeof(float)));
    glEnableVertexAttribArray(3);
    
    glBindVertexArray(0);
}

void Circle::draw() const{
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLE_STRIP, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
