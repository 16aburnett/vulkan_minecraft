#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;

layout(push_constant) uniform PushConstants {
    mat4 transform; // projection * view * model
    mat4 normalMatrix;
} pushConstants;

const vec3 lightDirection = normalize(vec3(1.0, -3.0, -1.0));
const vec3 ambientLight = vec3(0.02, 0.02, 0.02);

void main() {
    gl_Position = pushConstants.transform * vec4(position, 1.0);

    vec3 normalWorldSpace = normalize((mat3(pushConstants.normalMatrix) * normal));

    float lightIntensity = max(dot(normalWorldSpace, lightDirection), 0.0);

    fragColor = ambientLight + lightIntensity * color;
}