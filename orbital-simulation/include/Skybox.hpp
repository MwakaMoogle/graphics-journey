#ifndef SKYBOX_H
#define SKYBOX_H

#include <Shader.hpp>
#include <string>
#include <vector>

// https://learnopengl.com/Advanced-OpenGL/Cubemaps

class Skybox {
    public:
        // Constructor
        Skybox(const std::vector<std::string>& faces);

        // Destructor
        ~Skybox();
        
        // Methods
        void draw(const Shader& shader) const;

    private:
        unsigned int VAO, VBO;
        unsigned int textureID;

        // Methods
        void setupCube();
        void loadCubemap(const std::vector<std::string>& faces);

};

#endif
