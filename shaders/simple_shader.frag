#version 450

layout(location = 0) in vec3 color;

layout(location = 0) out vec4 outColor;

layout(push_constant) uniform PushConstants {
    mat4 modelMatrix; // projection * view * model
    mat4 normalMatrix;
} pushConstants;

void main() {
    outColor = vec4(color, 1.0);
}
