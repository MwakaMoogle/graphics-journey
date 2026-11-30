/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: Texture.hpp 
 * Description: Handles the textures for the program. A class that stores an OpenGl
 *              texture ID and provides two main methods: loading and bindidng.
 */
#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>
#include <string>

class Texture {
    public:
        // Constructors
        Texture();
        Texture(const std::string& fPath, bool flip = true); 

        // Destructor
        ~Texture();

        // Methods
        bool load(const std::string& fPath, bool flip = true);
        void bind(unsigned int texSlot = 0);
        unsigned int getTextureID();
        bool isLoaded();
        void destroy();
    private:
        unsigned int ID = 0;
        int width;
        int height;
        int nrChannels;
};

#endif 


