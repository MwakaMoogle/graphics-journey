#version 330 core

out vec4 fragColour;

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoords;

// Materrial Varaibles
uniform vec3 objectColour;
uniform float shininess;
uniform float specularStrength;
uniform sampler2D diffuseMap;
uniform bool useTexture;

// Light variables
struct PointLight {
    vec3 position;
    vec3 colour;
};
uniform vec3 viewPos;

// Set a maximum limit
#define MAX_LIGHTS 4
uniform PointLight lights[MAX_LIGHTS];
uniform int numLights; // Number of active lights

void main() { 
    vec3 norm = normalize(fragNormal);
    float ambientStrength = 0.02;
    vec3 baseColour = vec3(1.0f);
    float alpha;

    // Pick sampled Texture colour or fall back to flat object colour
    if (useTexture) {
        alpha = texture(diffuseMap, fragTexCoords).r;
    } else {
        alpha = 0.3f;
    }

    vec3 result = vec3(0.0);

    // Loop through however many lights are currently active
    for (int i = 0; i < numLights; i++) {
        // Ambient
        vec3 ambient = ambientStrength * lights[i].colour * baseColour;

        // Diffuse
        vec3 lightDir = normalize(lights[i].position - fragPos);
        float nDotL = dot(norm, lightDir);
        float diff = max(nDotL, 0.0);
        vec3 diffuse = diff * lights[i].colour * baseColour;

        // Accumulate
        result += (ambient + diffuse);
    }
    fragColour = vec4(result, alpha);
}

