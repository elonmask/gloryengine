// src/shaders/lighting.fs
#version 330

in vec3 fragPosition;
in vec3 fragNormal;

out vec4 finalColor;

uniform vec4 colDiffuse;
uniform vec4 ambient;
uniform vec3 viewPos;

uniform vec3 lightDir;
uniform vec3 lightColor;
uniform float lightIntensity;

void main()
{
    vec3 normal = normalize(fragNormal);
    vec3 L = normalize(-lightDir);
    float diff = max(0.0, dot(normal, L));
    vec3 diffuse = diff * lightColor * lightIntensity;

    vec3 V = normalize(viewPos - fragPosition);
    vec3 R = reflect(-L, normal);
    float spec = pow(max(0.0, dot(R, V)), 32.0);
    vec3 specular = spec * lightColor * lightIntensity * 0.3;

    vec4 lighting = ambient + vec4(diffuse + specular, 0.0);

    finalColor = colDiffuse * lighting;
}