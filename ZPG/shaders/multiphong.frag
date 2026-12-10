#version 330 core

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

uniform Material material;

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

out vec4 FragColor;

#define MAX_LIGHTS 5

struct Light
{
    vec4 position;
    vec4 diffuse;
    vec4 specular;
};

layout (std140) uniform LightBuffer
{
    Light lights[MAX_LIGHTS];
};

uniform int numberOfLights;

uniform vec3 spotColor;

uniform vec3 spotPosition;
uniform vec3 spotDir;
uniform bool flashlightOn;

uniform float ambientStrength;
uniform float diffuseStrength;
uniform float specularStrength;

uniform float constantAttenuation;
uniform float linearAttenuation;
uniform float quadraticAttenuation;

uniform vec3 viewPosition;

void main()
{
    vec3 normal = normalize(worldNormal);
    vec3 viewDirection = normalize(viewPosition - worldPosition);

    vec3 ambient = ambientStrength * material.ambient;

    vec3 result = ambient;

    for (int index = 0; index < numberOfLights; index++)
    {
        vec3 lightPosition = lights[index].position.xyz;
        vec3 lightColor = lights[index].diffuse.rgb;
        vec3 specularColor = lights[index].specular.rgb;

        float currentDiffuse = diffuseStrength;
        float currentSpecular = specularStrength;

        float currentLinear = linearAttenuation;
        float currentQuadratic = quadraticAttenuation;

        if (index == 3)
        {
            currentDiffuse = 4.0;
            currentSpecular = 0.8;

            currentLinear = 0.08;
            currentQuadratic = 0.025;
        }

        vec3 lightDirection;
        float attenuation = 1.0;

        if (lights[index].position.w == 1.0)
        {
            float distance = length(lightPosition - worldPosition);

            lightDirection = normalize(lightPosition - worldPosition);

            attenuation = 1.0 / (constantAttenuation + currentLinear * distance + currentQuadratic * distance * distance);
        }
        else
        {
            lightDirection = normalize(-lightPosition);
        }

        float diff = max(dot(normal, lightDirection), 0.0);

        vec3 diffuse = currentDiffuse * diff * lightColor * material.diffuse;

        vec3 reflectDirection = reflect(-lightDirection, normal);

        float spec = 0.0;

        if (diff > 0.0)
        {
            spec = pow(max(dot(viewDirection, reflectDirection), 0.0), material.shininess);
        }

        vec3 specular = currentSpecular * spec * specularColor * material.specular;

        result += (diffuse + specular) * attenuation;
    }

    if (flashlightOn)
    {
        vec3 spotLightDirection = normalize(spotPosition - worldPosition);
        vec3 directionToFragment = normalize(worldPosition - spotPosition);

        float spot = dot(normalize(spotDir), directionToFragment);

        float innerCutoff = cos(radians(12.5));
        float outerCutoff = cos(radians(17.5));

        float intensity = smoothstep(outerCutoff, innerCutoff, spot);

        float spotDistance = length(spotPosition - worldPosition);

        float spotDiff = max(dot(normal, spotLightDirection), 0.0);

        vec3 spotDiffuse = diffuseStrength * spotDiff * spotColor * material.diffuse;

        vec3 spotReflectDirection = reflect(-spotLightDirection, normal);

        float spotSpec = 0.0;

        if (spotDiff > 0.0)
        {
            spotSpec = pow(max(dot(viewDirection, spotReflectDirection), 0.0), material.shininess);
        }

        vec3 spotSpecular = specularStrength * spotSpec * spotColor * material.specular;

        float spotAttenuation = 1.0 / (constantAttenuation + linearAttenuation * spotDistance + quadraticAttenuation * spotDistance * spotDistance);

        result += (spotDiffuse + spotSpecular) * spotAttenuation * intensity;
    }

    FragColor = vec4(result, 1.0);
}
