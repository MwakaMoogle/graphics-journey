#include "Shader.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include <AsteroidBelt.hpp>
#include <Transform.hpp>
#include <vector>
#include <cmath>
#include <random>

const float PI = 3.14159265359f;

AsteroidBelt::AsteroidBelt(const Model& rockModel, unsigned int instanceCount, float radius, float offset, float orbitSpeed, float minScale, float maxScale) : 
    rockModel(rockModel),
    orbitSpeed(orbitSpeed),
    instanceCount(instanceCount) {
    setUpMatricies(rockModel, instanceCount, radius, offset, orbitSpeed, minScale, maxScale);
}

AsteroidBelt::~AsteroidBelt() {
    if (instanceVBO != 0) glDeleteBuffers(1, &instanceVBO);
}

void AsteroidBelt::setUpMatricies(const Model& rockModel, unsigned int instanceCount, float radius, float offset, float orbitSpeed, float minScale, float maxScale) {
    std::vector<glm::mat4> asteroids(instanceCount);

    // Randomise asteroid position, roation and scale
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
    std::normal_distribution<float> radialDist(0.0f, offset * 0.35f);
    std::normal_distribution<float> heightDist(0.0f, offset * 0.08f);
    std::uniform_real_distribution<float> scaleDist(minScale, maxScale);

    for (unsigned int i = 0; i < instanceCount; i++) {
       float theta = angleDist(rng);
       float r = radius + radialDist(rng);

       float x = r * std::cos(theta);
       float y = heightDist(rng);
       float z = r * std::sin(theta);
        
       Transform t;
       t.position = glm::vec3(x, y, z);
       t.rotation = glm::vec3(angleDist(rng), angleDist(rng), angleDist(rng));

       float u = scaleDist(rng);
       float s = minScale + std::pow(u, 3.5f) * (maxScale - minScale);
       t.scale = glm::vec3(s);

       asteroids[i] = t.getModelMatrix();
    }

    glGenBuffers(1, &instanceVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferData(GL_ARRAY_BUFFER, instanceCount * sizeof(glm::mat4), asteroids.data(), GL_STATIC_DRAW);

    for (const auto& mesh : rockModel.getMeshes()) {
        glBindVertexArray(mesh.getVAO());

        for (unsigned int i = 0; i < 4; i++) {
            glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(i * sizeof(glm::vec4)));
            glEnableVertexAttribArray(3 + i);
            glVertexAttribDivisor(3 + i, 1);
        }
        glBindVertexArray(0);
    }
    glBindBuffer(GL_ARRAY_BUFFER, 0);    
}

void AsteroidBelt::update(float dt) {
    rotationAngle += orbitSpeed * dt;
    if (rotationAngle >= 2 * PI) {
        rotationAngle -= 2 * PI;
    }
}

void AsteroidBelt::draw(const Shader &shader) {
    glm::mat4 beltRotation = glm::rotate(glm::mat4(1.0f), rotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    shader.setMat4("beltRotation", beltRotation);

    rockModel.bindTexture(shader);

    for (const auto& mesh : rockModel.getMeshes()) {
        glBindVertexArray(mesh.getVAO());
        glDrawElementsInstanced(GL_TRIANGLES, static_cast<GLsizei>(mesh.getIndexCount()), GL_UNSIGNED_INT, 0, instanceCount);
        glBindVertexArray(0);
    }
}


