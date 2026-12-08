#include <OrbitLine.hpp>
#include <cmath>
#include <glad/glad.h>

OrbitLine::OrbitLine() {

    float PI = 3.14159265359f;

    for (int i = 0; i < segments; i++) {
        float theta = (static_cast<float>(i) / segments) * 2.0f * PI;
        orbitVerts.push_back(std::cos(theta));
        orbitVerts.push_back(0.0f);
        orbitVerts.push_back(std::sin(theta));
    }

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, orbitVerts.size() * sizeof(float), orbitVerts.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void OrbitLine::draw() {
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINE_LOOP, 0, segments);
    glBindVertexArray(0);
} 
