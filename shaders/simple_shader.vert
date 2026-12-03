#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projectionViewMatrix;
    vec3 directionToLight;
} ubo;

layout(push_constant) uniform PushConstants {
    mat4 modelMatrix;
    mat4 normalMatrix;
} pushConstants;

const float ambientLight = 0.02;

void main() {
    gl_Position = ubo.projectionViewMatrix * pushConstants.modelMatrix * vec4(position, 1.0);

    vec3 normalWorldSpace = normalize(mat3(pushConstants.normalMatrix) * normal);

    float lightIntensity = ambientLight + max(dot(normalWorldSpace, ubo.directionToLight), 0);

    fragColor = lightIntensity * color;
}