// https://learnopengl.com/Model-Loading/Mesh

#ifndef MESH_H
#define MESH_H

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>

#include <glm/glm.hpp>
#include <vector>

// https://vulkan-tutorial.com/en/Loading_models#page_Vertex-deduplication
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;
    bool operator==(const Vertex& other) const {
        return position == other.position &&
            normal == other.normal &&
            texCoords == other.texCoords;
    }
};

namespace std {
    template<> struct hash<Vertex> {
        size_t operator()(const Vertex& vertex) const {
            size_t h1 = hash<glm::vec3>()(vertex.position);
            size_t h2 = hash<glm::vec3>()(vertex.normal);
            size_t h3 = hash<glm::vec2>()(vertex.texCoords);
            return ((h1 ^ (h2 << 1)) >> 1) ^ (h3 << 1);
        }
    };
}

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
        unsigned int getIndexCount() const;
    private:
        unsigned int VAO, VBO, EBO;
        unsigned int indexCount;

        // Methods
        void setupMesh(const std::vector<Vertex>& verticies, const std::vector<unsigned int>& indicies);
        void destroy();
};
#endif
