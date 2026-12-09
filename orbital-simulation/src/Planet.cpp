#include <Shader.hpp>
#include <Sphere.hpp>
#include <Planet.hpp>

// Constructor
Planet::Planet(Sphere* sP) {
    sphere = sP;
};


// Methods
void Planet::draw(const Shader& shader) const {
    glm::mat4 model = transform.getModelMatrix();
    shader.setMat4("model", model);
    shader.setVec3("objectColour", this->colour);
    shader.setFloat("shininess", this->shininess);
    shader.setFloat("specularStrength", this->specularStrength);
    shader.setVec3("atmosphereColour", this->atmosphereColour);
    shader.setFloat("alpha", this->alpha);

    // Textures
    if (diffuseTexture.isLoaded()) {
        diffuseTexture.bind();
        shader.setBool("useTexture", true);
        shader.setInt("diffuseMap", 0);
    } else {
        shader.setBool("useTexture", false);
    }
    if (specularMap.isLoaded()) {
        specularMap.bind(1);
        shader.setBool("useSpecularMap", true);
        shader.setInt("specularMap", 1);
    } else {
        shader.setBool("useSpecularMap", false);
    }
    if (nightMap.isLoaded()) {
        nightMap.bind(2);
        shader.setBool("useNightMap", true);
        shader.setInt("nightMap", 2);
    } else {
        shader.setBool("useNightMap", false);
    }

    sphere->draw();
};

void Planet::update(float deltaTime, glm::vec3 centrePoint) {
    // Planet Rotation
    transform.rotation.y += rotationSpeed * deltaTime;

    if (orbitalSpeed > 0.0f) {
        orbitalAngle += orbitalSpeed * deltaTime;
    
        // Orbit -Unit Circle Mapping
        transform.position.x = centrePoint.x + (std::cos(orbitalAngle) * orbitalRadius);
        transform.position.z = centrePoint.z + (std::sin(orbitalAngle) * orbitalRadius);

        // Keep Y reletive to centre
        transform.position.y = centrePoint.y;
    } else {
        transform.position = centrePoint;
    }
};
