#version 330 core
out vec4 fragColour;

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoords;

// Materrial Varaibles
uniform vec3 objectColour;
uniform float shininess;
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
    vec3 norm = gl_FrontFacing ? normalize(fragNormal) : -normalize(fragNormal); // For if the camera is underneath the ring
    vec3 viewDir = normalize(viewPos - fragPos);
    float ambientStrength = 0.1;
    float specularStrength = 0.5;
    vec3 baseColour;
    float alpha = 1.0f;

    // Pick sampled Texture colour or fall back to flat object colour
    if (useTexture) {
       vec4 texColour = texture(diffuseMap, fragTexCoords);
        baseColour = texColour.rgb;
        alpha = texColour.a;
        if (texColour.a < 0.05f) {
            discard;
        }
    } else {
        baseColour = objectColour;
    }

    vec3 result = vec3(0.0);

    // Loop through however many lights are currently active
    for (int i = 0; i < numLights; i++) {
        // Ambient
        vec3 ambient = ambientStrength * lights[i].colour * baseColour;

        // Diffuse
        vec3 lightDir = normalize(lights[i].position - fragPos);
        float diff = abs(dot(norm, lightDir));
        vec3 diffuse = diff * lights[i].colour * baseColour;

        // Accumulate
        result += (ambient + diffuse);
    }
    fragColour = vec4(result, alpha);
}
