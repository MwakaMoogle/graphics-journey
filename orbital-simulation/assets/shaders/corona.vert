/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: corona.vert 
 * Description: Transparent optical halo shader. Uses an inverted view-angle
 *              calculation to generate an alpha gradient for additive blending.
 * AI Use:      I asked AI how I would create the glow effect of the sun. 
 *              
 */
#version 330 core 
layout (location = 0) in vec3 pos;
layout (location = 2) in vec3 normal;

out vec3 fragPos;
out vec3 fragNormal;

// Matricies for 3d transformation
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(pos, 1.0);
    fragPos = vec3(model * vec4(pos, 1.0));
    fragNormal = mat3(transpose(inverse(model))) * normal;
}
