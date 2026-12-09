/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Texture.cpp
 * Author: Dylan Mwakasekele
 * Description: Loads 2D image files via stb_image, uploads them as OpenGL
 *              mipmapped textures, and manages GPU texture lifecycle with
 *              C++ move semantics.
 * References: https://github.com/nothings/stb (stb_image.h)
 *             https://solarianprogrammer.com/2019/06/10/c-programming-reading-writing-images-stb_image-libraries/
 */

#include <Shader.hpp>
#include <Texture.hpp>
#include <cstdio>
#include <iostream>
#include <ostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

// Default constructor: initialises an empty texture handle
Texture::Texture() : ID(0), width(0), height(0), nrChannels(0) {}  

// Parameterised constructor: immediately loads an image from disk onto the GPU
Texture::Texture(const std::string& fPath, bool flip) : ID(0), width(0), height(0), nrChannels(0) {
    load(fPath, flip);
}

// Destructor: releases the OpenGL texture object if allocated
Texture::~Texture() {
    destroy();
}

// Move constructor: transfers ownership of the OpenGL texture ID and resets the source
// so temporary Planet objects moved into vectors do not delete active GPU textures
Texture::Texture(Texture&& other) noexcept : ID(other.ID), width(other.width), height(other.height), nrChannels(other.nrChannels) {
    // Nullify the previous object by setting everything to 0
    other.ID = 0;
    other.width = 0;
    other.height = 0;
    other.nrChannels = 0;
}

// Move assignment operator: frees any currently held texture before taking ownership from other
Texture& Texture::operator=(Texture &&other) noexcept {
    if (this != &other) {
        destroy();

        ID = other.ID;
        width = other.width;
        height = other.height;
        nrChannels = other.nrChannels;

        other.ID = 0;
        other.width = 0;
        other.height = 0;
        other.nrChannels = 0;
    }
    return *this;
}

// Loads an image from fPath using stb_image, configures wrapping/filtering,
// uploads pixel data to OpenGL, and generates mipmaps
// Reference: https://solarianprogrammer.com/2019/06/10/c-programming-reading-writing-images-stb_image-libraries/
bool Texture::load(const std::string& fPath, bool flip, bool clampToEdge) {
    if (ID != 0) {
        destroy();
    }
    stbi_set_flip_vertically_on_load(flip);

    // Use GL_CLAMP_TO_EDGE for radial ring textures to prevent outer/inner edge bleeding;
    // use GL_REPEAT for seamless spherical planetary maps
    GLenum wrapMode = clampToEdge ? GL_CLAMP_TO_EDGE : GL_REPEAT;
    
    // Read the image file into host memory
    unsigned char* data = stbi_load(fPath.c_str(), &width, &height, &nrChannels, 0);

    // Check for loading errors
    if (data == nullptr) {
        std::cerr << "ERROR::TEXTURE_LOADING_ERROR\n" << fPath << "\n" << stbi_failure_reason() << ERROR_LINE << std::endl;
        return false;
    } else {
        printf("SUCCESS::LOADED_TEXTURE: %s\n", fPath.c_str()); 
    }

    // Map image channel count to the corresponding OpenGL pixel format
    GLenum format = GL_RGB;
    if (nrChannels == 1) {
        format = GL_RED;
    } else if (nrChannels == 3) {
        format = GL_RGB;
    } else if (nrChannels == 4) {
        format = GL_RGBA;
    }

    printf("Width: %d, Height: %d, nrChannels: %d\n", width, height, nrChannels);

    // Generate and bind the GPU texture
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    // Set wrapping and trilinear mipmap filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Upload pixel data and build mipmaps
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    // Free CPU-side image buffer and unbind texture
    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    return true;
}

// Activates the specified texture unit slot and binds this texture to GL_TEXTURE_2D
void Texture::bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, ID);
}

// Returns the underlying OpenGL texture object handle
unsigned int Texture::getTextureID() const {
    return ID;
}

// Returns true if a valid OpenGL texture has been uploaded
bool Texture::isLoaded() const {
    return ID != 0;
}

// Deletes the OpenGL texture resource if valid and resets ID to 0
void Texture::destroy() {
    if (Texture::isLoaded()) {
        printf("Texture Destroyed ID: %d\n", ID);
        glDeleteTextures(1, &ID);
        ID = 0;
    }
}
