/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Mesh.cpp
 * Author: Dylan Mwakasekele
 * Description: Encapsulates OpenGL vertex array and buffer objects (VAO, VBO, EBO)
 *              for indexed 3D meshes with move semantics to safely manage GPU handles.
 */

#include <Mesh.hpp>
#include <cstddef>
#include <glad/glad.h>

// Constructor: stores index count and uploads vertex/index buffers to the GPU
Mesh::Mesh(const std::vector<Vertex>& verticies, const std::vector<unsigned int>& indicies) : VAO(0), VBO(0), EBO() {
    this->indexCount = indicies.size();

    setupMesh(verticies, indicies);
}

// Destructor: frees owned OpenGL buffer and vertex array handles
Mesh::~Mesh() {
    destroy();
}

// Move constructor: transfers ownership of OpenGL buffer IDs and zeroes the source
// so its destructor does not delete active GPU resources
Mesh::Mesh(Mesh&& other) noexcept : VAO(other.VAO), VBO(other.VBO), EBO(other.EBO), indexCount(other.indexCount) {
    other.VAO = 0;
    other.VBO = 0;
    other.EBO = 0;
    other.indexCount = 0;
}

// Move assignment operator: releases existing GPU handles before taking ownership from other
Mesh& Mesh::operator=(Mesh &&other) noexcept {
    if (this != &other) {
        destroy();

        VAO = other.VAO;
        VBO = other.VBO;
        EBO = other.EBO;
        indexCount = other.indexCount;

        other.VAO = 0;
        other.VBO = 0;
        other.EBO = 0;
        other.indexCount = 0;
    }
    return *this; 
}

// Allocates VAO, VBO, and EBO and configures vertex attribute pointers (position, normal, UV)
void Mesh::setupMesh(const std::vector<Vertex>& verticies, const std::vector<unsigned int>& indicies) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, verticies.size() * sizeof(Vertex), verticies.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicies.size() * sizeof(unsigned int), indicies.data(), GL_STATIC_DRAW);

    // Location 0: Position (3 floats, offset 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    // Location 1: Normal (3 floats)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    // Location 2: TexCoords (2 floats)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

// Binds the mesh VAO and issues an indexed triangle draw call
void Mesh::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// Safely deletes non-zero OpenGL VAO, VBO, and EBO handles
void Mesh::destroy() {
    if (VAO != 0) glDeleteVertexArrays(1, &VAO);
    if (VBO != 0) glDeleteBuffers(1, &VBO);
    if (EBO != 0) glDeleteBuffers(1, &EBO);
}

// Returns the number of element indices in this mesh
unsigned int Mesh::getIndexCount() const {
    return indexCount;
}

// Returns the OpenGL Vertex Array Object handle (used for instanced attribute setup)
unsigned int Mesh::getVAO() const {
    return VAO;
}
