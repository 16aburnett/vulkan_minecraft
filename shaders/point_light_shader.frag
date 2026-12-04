#version 450

layout(location = 0) in vec2 fragOffset;
layout(location = 1) flat in int fragLightIndex;
layout(location = 0) out vec4 fragColor;

struct PointLight {
    vec4 position; // w is unused
    vec4 color; // w is intensity
};

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is intensity
    PointLight pointLights[6];
} ubo;

void main() {
    float distance = sqrt(dot(fragOffset, fragOffset));
    if (distance > 1.0) {
        // Ignore fragments outside the light's influence radius
        discard;
    }
    fragColor = vec4(ubo.pointLights[fragLightIndex].color.rgb, 1.0);
}
