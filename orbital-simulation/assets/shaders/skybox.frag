#version 330 core
in vec3 fragTexCoords;

out vec4 fragColour;

uniform samplerCube skybox;

void main() {
    fragColour = texture(skybox, fragTexCoords);
}

