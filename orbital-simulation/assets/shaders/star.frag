/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: star.frag 
 * Description: Emissive material shader for light sources. Uses a view-angle
 *              dot product to simulate a bright star core with dark edges,
 *               without computing directional shadows.
 */

#version 330 core
out vec4 fragColour;

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoords;

uniform vec3 objectColour;
uniform vec3 viewPos;
uniform sampler2D diffuseMap;
uniform bool useTexture;

void main() {
    vec3 norm = normalize(fragNormal);
    vec3 viewDir = normalize(viewPos - fragPos);

    vec3 baseColour = useTexture ? texture(diffuseMap, fragTexCoords).rgb : objectColour;

    // Intensity - based on viewing angle
    float intensity = max(dot(norm, viewDir), 0.0);
    
    // Edge colour of the sar - dynamicly increases the saturation/contrast
    vec3 edgeColour = pow(baseColour, vec3(2.5) * 0.75);

    // Blend from the edge colour to the object colour
    vec3 finalColour = mix(edgeColour, baseColour, intensity);

    fragColour = vec4(finalColour, 1.0);
}
