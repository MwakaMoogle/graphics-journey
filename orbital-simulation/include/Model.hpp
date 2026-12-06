// https://learnopengl.com/Model-Loading/Model

#ifndef MODEL_H
#define MODEL_H

#include <Mesh.hpp>
#include <Texture.hpp>
#include <Shader.hpp>
#include <string>
#include <vector>

class Model {
    public:
        // Constructor
        Model(const std::string& objPath);

        // Methods
        void draw(const Shader& shader) const;
        const std::vector<Mesh>& getMeshes() const { return meshes;};
        void bindTexture(const Shader& shader) const;
    private:
        std::vector<Mesh> meshes;
        Texture diffuseTexture;
        bool hasTexture = false;

        // Methods
        void loadModel(const std::string& objPath);
};

#endif
