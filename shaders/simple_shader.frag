#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec3 fragPositionWorldSpace;
layout(location = 2) in vec3 fragNormalWorldSpace;

layout(location = 0) out vec4 outColor;

const int MAX_POINT_LIGHTS = 6;

struct PointLight {
    vec4 position; // w is unused
    vec4 color; // w is intensity
};

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is intensity
    PointLight pointLights[MAX_POINT_LIGHTS];
} ubo;

layout(push_constant) uniform PushConstants {
    mat4 modelMatrix;
    mat4 normalMatrix;
} pushConstants;

void main() {
    vec3 ambientLight = ubo.ambientLightColor.rgb * ubo.ambientLightColor.w;
    vec3 diffuseLight = vec3(0.0);
    for (int i = 0; i < MAX_POINT_LIGHTS; ++i) {
        vec3 directionToLight = ubo.pointLights[i].position.xyz - fragPositionWorldSpace;
        // 1 / distance^2
        // Note: dot product of a vector with itself gives the squared length of the vector
        float attenuation = 1.0 / (dot(directionToLight, directionToLight));
        vec3 lightColor = ubo.pointLights[i].color.rgb * ubo.pointLights[i].color.w * attenuation;
        // Note: remember to normalize the normal vector as that gets interpolated across the fragment
        vec3 diffuseLightFragment = lightColor * max(dot(normalize(fragNormalWorldSpace), normalize(directionToLight)), 0);
        diffuseLight += diffuseLightFragment;
    }
    outColor = vec4((ambientLight + diffuseLight) * fragColor, 1.0);
}
