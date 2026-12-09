/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Model.cpp
 * Author: Dylan Mwakasekele
 * Description: Loads external Wavefront (.obj) 3D models and associated MTL
 *              diffuse textures into indexed Mesh objects using tinyobjloader.
 * References: https://github.com/tinyobjloader/tinyobjloader
 *             https://vulkan-tutorial.com/Loading_models
 */

#include "Texture.hpp"
#include <Model.hpp>
#include <iostream>
#include <vector>
#include <unordered_map>

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

// Constructor: parses and uploads the Wavefront .obj model at objPath
Model::Model(const std::string& objPath) {
    loadModel(objPath);
}

// Parses shapes, vertex attributes, and material textures from an .obj/.mtl file
// References: https://vulkan-tutorial.com/Loading_models
//             https://github.com/tinyobjloader/tinyobjloader
void Model::loadModel(const std::string& objPath) {
    std::string directory = objPath.substr(0, objPath.find_last_of("/\\") + 1);
    
    // Load geometry and material definitions via tinyobjloader
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, objPath.c_str(), directory.c_str());

    if (!warn.empty()) std::cout << "TINYOBJ WARN: " << warn << std::endl;
    if (!err.empty()) std::cerr << "TINYOBJ ERR: " << err << std::endl;
    if (!ret) return;

    // Unpack shapes into indexed Mesh objects, deduplicating shared vertices via a hash map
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

            if (index.texcoord_index >= 0) {
                vertex.texCoords = {
                    attrib.texcoords[2 * index.texcoord_index + 0],
                    attrib.texcoords[2 * index.texcoord_index + 1]
                };
            }
        
            // Reuse existing vertex index if this exact position/normal/UV combination already exists
            if (uniqueVertices.count(vertex) == 0) {
                uniqueVertices[vertex] = static_cast<unsigned int>(vertices.size());
                vertices.push_back(vertex);
            }
            indicies.push_back(uniqueVertices[vertex]);
        }
        meshes.emplace_back(vertices, indicies);
    }

    // Load the primary diffuse texture declared in the .mtl file if available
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

// Binds the model's diffuse texture to texture unit 0 and updates shader uniforms
void Model::bindTexture(const Shader &shader) const {
    shader.setBool("useTexture", hasTexture);
    if (hasTexture) {
        diffuseTexture.bind();
        shader.setInt("diffuseMap", 0);
    }
}

// Binds textures and draws all sub-meshes belonging to the model
void Model::draw(const Shader &shader) const {
    bindTexture(shader);
    for (const auto& mesh : meshes) {
        mesh.draw();
    }
}
