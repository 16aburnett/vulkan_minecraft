#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;

layout(set = 0, binding = 0) uniform GlobalUbo {
    mat4 projectionViewMatrix;
    vec4 ambientLightColor; // w is intensity
    vec4 lightPosition; // w is unused
    vec4 lightColor; // w is intensity
} ubo;

layout(push_constant) uniform PushConstants {
    mat4 modelMatrix;
    mat4 normalMatrix;
} pushConstants;

void main() {
    vec4 positionWorldSpace = pushConstants.modelMatrix * vec4(position, 1.0);
    gl_Position = ubo.projectionViewMatrix * positionWorldSpace;

    vec3 normalWorldSpace = normalize(mat3(pushConstants.normalMatrix) * normal);

    vec3 directionToLight = ubo.lightPosition.xyz - positionWorldSpace.xyz;
    // Note: dot product of a vector with itself gives the squared length of the vector
    float attenuation = 1.0 / (dot(directionToLight, directionToLight));

    vec3 lightColor = ubo.lightColor.rgb * ubo.lightColor.w;
    vec3 ambientLight = ubo.ambientLightColor.rgb * ubo.ambientLightColor.w;
    vec3 diffuseLight = lightColor * max(dot(normalWorldSpace, normalize(directionToLight)), 0) * attenuation;

    fragColor = (ambientLight + diffuseLight) * color;
}