/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: Sphere.hpp 
 * Description: Procedural geometry generator. Calculates vertex positions,
 *              normals, and indicies for a 2D mathematical circle and manages
 *              its Vertex Array Object (VAO) state.
 */

#ifndef CIRCLE_H
#define CIRCLE_H

class Circle {
    public:
        // Constructor
        Circle(unsigned int segments, float innerRadius = 0.0f, float outerRadius = 1.0f);

        // Functions 
        void draw() const;

    private:
        unsigned int VAO;           // Stores all the attribute settings
        unsigned int VBO;           // Buffer storing the raw data (postions, colours, normals)
        unsigned int EBO;           // Buffer storing the indicies (how the verticies connect into triangles)
        unsigned int indexCount;    // How many triangles points to draw
};

#endif
