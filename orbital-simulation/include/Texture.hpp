/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: Texture.hpp 
 * Description: Handles the textures for the program. A class that stores an OpenGl
 *              texture ID and provides two main methods: loading and bindidng.
 */
#ifndef TEXTURE_H
#define TEXTURE_H

/*
 *
 *Resources: https://learnopengl.com/code_viewer_gh.php?code=src/6.pbr/1.1.lighting/lighting.cpp - loadTexture()
 */

#include <glad/glad.h>
#include <string>

class Texture {
    public:
        // Constructors
        Texture();
        Texture(const std::string& fPath, bool flip = true); 

        // Destructor
        ~Texture();

        /*
         * Because SolarSystem stores Planet objects in a std::vector, copying a Planet
         * during push_back() will copy its Texture object. If ~Texture calls destroy(),
         * the temporary copy's destructor will wipe the texture off the GPU while the real
         * planet still holds the same ID, leaving two blank planets.
         *
         * To avoid this I've opted to disable copying on Texture, and implement a move constructor
         * and move assigment operator, that take the textrue ID and set the 'moved from' object's 
         * ID to 0.
         */
        
        // Disable copying - prevents two objects from owning/deleting the same GPU ID
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;
        
        // Enable moving - transfrs ownership of the GPU ID
        Texture(Texture&& other) noexcept;
        Texture& operator=(Texture&& other) noexcept;

        // Methods
        bool load(const std::string& fPath, bool flip = false, bool clampToEdge = false);
        void bind(unsigned int slot = 0) const;
        unsigned int getTextureID() const;
        bool isLoaded() const;
        void destroy();

    private:
        unsigned int ID = 0;
        int width;
        int height;
        int nrChannels;
};

#endif 


