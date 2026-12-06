#include "Texture.hpp"
#include <Model.hpp>
#include <iostream>
#include <vector>
#include <unordered_map>

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

Model::Model(const std::string& objPath) {
    loadModel(objPath);
}

/*
 * Referecences: https://vulkan-tutorial.com/Loading_models
 *               https://github.com/tinyobjloader/tinyobjloader
 */
void Model::loadModel(const std::string& objPath) {
    std::string directory = objPath.substr(0, objPath.find_last_of("/\\") + 1);
    
    // Load the file
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, objPath.c_str(), directory.c_str());

    if (!warn.empty()) std::cout << "TINYOBJ WARN: " << warn << std::endl;
    if (!err.empty()) std::cerr << "TINYOBJ ERR: " << err << std::endl;
    if (!ret) return;

    // Unpack shapes into mesh objects
    for (const auto& shape : shapes) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indicies;
        std::unordered_map<Vertex, unsigned int> uniqueVertices;

        for (const auto& index : shape.mesh.indices) {
            Vertex vertex{};

            vertex.position = {
                attrib.vertices[3 * index.vertex_index + 0],
                attrib.vertices[3 * index.vertex_index + 1],
                attrib.vertices[3 * index.vertex_index + 2]
            };

            if (index.normal_index >= 0) {
                vertex.normal = {
                    attrib.normals[3 * index.normal_index + 0],
                    attrib.normals[3 * index.normal_index + 1],
                    attrib.normals[3 * index.normal_index + 2],
                };
            }

            if (index.texcoord_index >=0) {
                vertex.texCoords = {
                    attrib.texcoords[2 * index.texcoord_index + 0],
                    attrib.texcoords[2 * index.texcoord_index + 1]
                };
            }
        
            
            if (uniqueVertices.count(vertex) == 0) {
                uniqueVertices[vertex] = static_cast<unsigned int>(vertices.size());
                vertices.push_back(vertex);
            }
            indicies.push_back(uniqueVertices[vertex]);

        }
        meshes.emplace_back(vertices, indicies);
    }

    std::cout << "Materials found: " << materials.size() << std::endl;
    if (!materials.empty()) {
        std::cout << "Diffuse texname: '" << materials[0].diffuse_texname << "'" << std::endl;
    }
    if (!materials.empty() && !materials[0].diffuse_texname.empty()) {
        std::string texPath = directory + materials[0].diffuse_texname;
        diffuseTexture.load(texPath);
        hasTexture = true;
    }
}

void Model::bindTexture(const Shader &shader) const {
    shader.setBool("useTexture", hasTexture);
    if (hasTexture) {
        diffuseTexture.bind();
        shader.setInt("diffuseMap", 0);
    }
}

void Model::draw(const Shader &shader) const {
        bindTexture(shader);
        for (const auto& mesh : meshes) {
            mesh.draw();
        }
}

