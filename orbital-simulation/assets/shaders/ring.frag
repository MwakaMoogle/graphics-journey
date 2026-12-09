#version 330 core
out vec4 fragColour;

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoords;
in vec4 fragPosLightSpace;

// Materrial Varaibles
uniform vec3 objectColour;
uniform float alpha;
uniform float shininess;
uniform sampler2D diffuseMap;
uniform sampler2D shadowMap;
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


// https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping
float calculateShadow(vec4 lightSpacePos, float nDotL) {
    vec3 projCoords = lightSpacePos.xyz / lightSpacePos.w;
    projCoords = projCoords * 0.5 + 0.5;

    // Keep fragments beyond shadow's far plane unshadowed
    if (projCoords.z > 1.0) {
        return 0.0;
    }

    // prevents shadow artifacts on a curved surface
    float bias = max(0.005 * (1.0 - nDotL), 0.0005);
   
    float currentDepth = projCoords.z;

    // https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping (PCF) - Preventing blocky shadows
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);

    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    return shadow / 9.0;
}

void main() {
    vec3 norm = gl_FrontFacing ? normalize(fragNormal) : -normalize(fragNormal); // For if the camera is underneath the ring
    vec3 viewDir = normalize(viewPos - fragPos);
    float ambientStrength = 0.1;
    float specularStrength = 0.5;
    vec3 baseColour;
    float fragAlpha = 1.0;

    // Pick sampled Texture colour or fall back to flat object colour
    if (useTexture) {
       vec4 texColour = texture(diffuseMap, fragTexCoords);
        baseColour = texColour.rgb;
        fragAlpha = texColour.a - alpha;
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
        float nDotL = dot(norm, lightDir);
        float diff = max(nDotL, 0.0);
        vec3 diffuse = diff * lights[i].colour * baseColour;

        // Shadow factor
        float shadow = (i == 0) ? calculateShadow(fragPosLightSpace, nDotL) : 0.0;


        // Accumulate
        result += (ambient + (1.0 - shadow) * diffuse);
    }
    fragColour = vec4(result, fragAlpha);
}
