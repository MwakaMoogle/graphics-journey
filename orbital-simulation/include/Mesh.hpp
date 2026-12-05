// https://learnopengl.com/Model-Loading/Mesh

#ifndef MESH_H
#define MESH_H

#include <glm/glm.hpp>
#include <vector>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;
};

class Mesh {
    public:
        // Constructor
        Mesh(const std::vector<Vertex>& verticies, const std::vector<unsigned int>& indicies);

        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;

        Mesh(Mesh&& other) noexcept;
        Mesh& operator=(Mesh&& other) noexcept;

        // Destructor
        ~Mesh();

        // Methods
        void draw() const;
        unsigned int getVAO() const;
    private:
        unsigned int VAO, VBO, EBO;
        unsigned int indexCount;

        // Methods
        void setupMesh(const std::vector<Vertex>& verticies, const std::vector<unsigned int>& indicies);
        void destroy();
};
#endif
