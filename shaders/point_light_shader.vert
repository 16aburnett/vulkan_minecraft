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
layout(location = 1) flat out int fragLightIndex;

struct PointLight {
    vec4 position; // w is unused
    vec4 color; // w is intensity
};

const int MAX_POINT_LIGHTS = 16;
layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    mat4 inverseView;
    vec4 ambientLightColor; // w is intensity
    PointLight pointLights[MAX_POINT_LIGHTS];
    int numPointLights;
} ubo;

const float LIGHT_RADIUS = 0.1;

void main() {
    int numVerticesPerLight = 6;
    int lightIndex = gl_VertexIndex / numVerticesPerLight;
    int offsetIndex = gl_VertexIndex % numVerticesPerLight;
    fragOffset = OFFSETS[offsetIndex];
    fragLightIndex = lightIndex;
    // Convert light position to camera space to make it easier to apply the offset with less operations
    vec4 lightPositionCameraSpace = ubo.view * vec4(ubo.pointLights[lightIndex].position.xyz, 1.0);
    vec4 vertexPositionCameraSpace = lightPositionCameraSpace + LIGHT_RADIUS * vec4(fragOffset, 0.0, 0.0);
    gl_Position = ubo.projection * vertexPositionCameraSpace;
}