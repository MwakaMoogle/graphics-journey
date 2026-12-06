#version 330 core   
layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoords;
layout (location = 3) in mat4 instanceMatrix;

out vec3 fragPos;
out vec3 fragNormal;
out vec2 fragTexCoords;

uniform mat4 beltRotation;
uniform mat4 view;
uniform mat4 projection;

void main() {
    mat4 model = beltRotation * instanceMatrix;
    fragPos = vec3(model * vec4(pos, 1.0));
    fragNormal = mat3(transpose(inverse(model))) * normal;
    fragTexCoords = texCoords;
    gl_Position = projection * view * vec4(fragPos, 1.0);
}
