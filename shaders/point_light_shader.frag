#version 450

layout(location = 0) in vec2 fragOffset;
layout(location = 0) out vec4 fragColor;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is intensity
    vec4 lightPosition; // w is unused
    vec4 lightColor; // w is intensity
} ubo;

void main() {
    float distance = sqrt(dot(fragOffset, fragOffset));
    if (distance > 1.0) {
        // Ignore fragments outside the light's influence radius
        discard;
    }
    fragColor = vec4(ubo.lightColor.rgb, 1.0);
}
