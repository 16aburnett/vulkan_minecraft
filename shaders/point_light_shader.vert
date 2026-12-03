#version 450

const vec2 OFFSETS[6] = vec2[](
    vec2(-1.0, -1.0),
    vec2(-1.0,  1.0),
    vec2( 1.0, -1.0),
    vec2( 1.0, -1.0),
    vec2(-1.0,  1.0),
    vec2( 1.0,  1.0)
);

layout(location = 0) out vec2 fragOffset;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is intensity
    vec4 lightPosition; // w is unused
    vec4 lightColor; // w is intensity
} ubo;

const float LIGHT_RADIUS = 0.1;

void main() {
    fragOffset = OFFSETS[gl_VertexIndex];
    // Convert light position to camera space to make it easier to apply the offset with less operations
    vec4 lightPositionCameraSpace = ubo.view * vec4(ubo.lightPosition.xyz, 1.0);
    vec4 vertexPositionCameraSpace = lightPositionCameraSpace + LIGHT_RADIUS * vec4(fragOffset, 0.0, 0.0);
    gl_Position = ubo.projection * vertexPositionCameraSpace;
}