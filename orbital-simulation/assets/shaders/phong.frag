/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: phong.frag 
 * Description: Implements the Phong reflection model. Calculates directinoal
 *              shadows, ambient light, and specular hifhlights for opaque bodies.
 */
#version 330 core
out vec4 fragColour;

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoords;
in vec4 fragPosLightSpace;

// Materrial Varaibles
uniform vec3 objectColour;
uniform vec3 atmosphereColour;
uniform float shininess;
uniform float specularStrength;
uniform float alpha;
uniform sampler2D diffuseMap;
uniform sampler2D specularMap;
uniform sampler2D nightMap;
uniform sampler2D shadowMap;
uniform bool useTexture;
uniform bool useSpecularMap;
uniform bool useNightMap;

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
    vec3 norm = normalize(fragNormal);
    vec3 viewDir = normalize(viewPos - fragPos);
    float ambientStrength = 0.1;
    vec3 baseColour;
    float mask;

    // Pick sampled Texture colour or fall back to flat object colour
    if (useTexture) {
        baseColour = texture(diffuseMap, fragTexCoords).rgb;
    } else {
        baseColour = objectColour;
    }
    if (useSpecularMap) {
        mask = texture(specularMap, fragTexCoords).r;
    } else {
        mask = 1.0f;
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

        /* 
        * Atmosphere rim glow using a simplified Schlick-Frensel approx. 
        * https://learnopengl.com/PBR/Theory (Fresnel equation)
        * https://en.wikipedia.org/wiki/Schlick%27s_approximation
        * Where the base reflectivity (F0) is 0, and a lower exponent
        * for a softer and wider look.
        */
        float cosTheta = max(dot(norm, viewDir), 0.0);
        float rim = pow(1.0f - cosTheta, 3.5); 
        float sunMask = smoothstep(-0.2, 0.3, nDotL);
        vec3 atmosphere = (atmosphereColour * rim * sunMask) * 0.85;

        // Specular
        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
        vec3 specular = (specularStrength * spec * lights[i].colour) * mask;

        // Shadow factor
        float shadow = (i == 0) ? calculateShadow(fragPosLightSpace, nDotL) : 0.0;

        // Accumulate
        result += (ambient + (1.0 - shadow) * (diffuse + atmosphere + specular));

        if (useNightMap) {
            float nightFactor = smoothstep(0.15, -0.15, nDotL);
            vec3 nightColour = texture(nightMap, fragTexCoords).rgb;
            result += nightColour * nightFactor;
        }
    }
    fragColour = vec4(result, alpha);
}
