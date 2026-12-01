/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: star.vert 
 * Description: Emissive material shader for light sources. Uses a view-angle
 *              dot product to simulate a bright star core with dark edges,
 *               without computing directional shadows.
 */

#version 330 core 
layout (location = 0) in vec3 pos;
layout (location = 1) in vec4 colour;
layout (location = 2) in vec3 normal;
layout (location = 3) in vec2 texCoords;

out vec3 fragPos;
out vec3 fragNormal;
out vec2 fragTexCoords;

// Matricies for 3d transformation
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(pos, 1.0);
    
    fragPos = vec3(model * vec4(pos, 1.0));
    fragNormal = mat3(transpose(inverse(model))) * normal;
    fragTexCoords = texCoords;
}
