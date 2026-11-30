#include "Shader.hpp"
#include <Texture.hpp>
#include <cstdio>
#include <iostream>
#include <ostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

// Constructors
Texture::Texture() : ID(0), width(0), height(0), nrChannels(0) {}  
Texture::Texture(const std::string& fPath, bool flip) : ID(0), width(0), height(0), nrChannels(0) {
    load(fPath, flip);
}

// Destructor
Texture::~Texture() {
    destroy();
}

// Methods

//Takes a file path for an texture image, and returns if it was read successfully or not
// https://solarianprogrammer.com/2019/06/10/c-programming-reading-writing-images-stb_image-libraries/
bool Texture::load(const std::string& fPath, bool flip) {
    if (ID != 0) {
        destroy();
    }
    stbi_set_flip_vertically_on_load(flip);
    
    // read the image file and store it
    unsigned char* data = stbi_load(fPath.c_str(), &width, &height, &nrChannels, 0);

    // check for loading errors
    if (data == nullptr) {
        std::cerr << "ERROR::TEXTURE_LOADING_ERROR\n" << fPath << "\n" << stbi_failure_reason() << ERROR_LINE << std::endl;
        return false;
    }

    // Map channel count to OpenGl format
    GLenum format = GL_RGB;
    if (nrChannels == 1) {
        format = GL_RED;
    } else if (nrChannels == 3) {
        format = GL_RGB;
    } else if (nrChannels == 4) {
        format = GL_RGBA;
    }

    // Generate and bind the GPU texture
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    // Set wrapping and filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Upload pixel data and build minmaps 
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format,  GL_UNSIGNED_BYTE, data);

    // Clean up
    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    return true;

}
