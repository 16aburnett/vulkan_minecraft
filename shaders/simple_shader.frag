#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec3 fragPositionWorldSpace;
layout(location = 2) in vec3 fragNormalWorldSpace;

layout(location = 0) out vec4 outColor;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projectionViewMatrix;
    vec4 ambientLightColor; // w is intensity
    vec4 lightPosition; // w is unused
    vec4 lightColor; // w is intensity
} ubo;

layout(push_constant) uniform PushConstants {
    mat4 modelMatrix; // projection * view * model
    mat4 normalMatrix;
} pushConstants;

void main() {
    vec3 directionToLight = ubo.lightPosition.xyz - fragPositionWorldSpace;
    // 1 / distance^2
    // Note: dot product of a vector with itself gives the squared length of the vector
    float attenuation = 1.0 / (dot(directionToLight, directionToLight));
    vec3 lightColor = ubo.lightColor.rgb * ubo.lightColor.w * attenuation;
    vec3 ambientLight = ubo.ambientLightColor.rgb * ubo.ambientLightColor.w;
    // Note: remember to normalize the normal vector as that gets interpolated across the fragment
    vec3 diffuseLight = lightColor * max(dot(normalize(fragNormalWorldSpace), normalize(directionToLight)), 0);
    outColor = vec4((ambientLight + diffuseLight) * fragColor, 1.0);
}
