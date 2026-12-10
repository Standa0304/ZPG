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

uniform vec3 lightPosition;
uniform vec3 lightColor;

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

    float distance = length(lightPosition - worldPosition);

    vec3 lightDirection = normalize(lightPosition - worldPosition);

    vec3 viewDirection = normalize(viewPosition - worldPosition);

    vec3 ambient = ambientStrength * lightColor * material.ambient;

    float diff = max(dot(normal, lightDirection), 0.0);

    vec3 diffuse = diffuseStrength * diff * lightColor * material.diffuse;

    vec3 reflectDirection = reflect(-lightDirection, normal);

    float spec = 0.0;

    if (diff > 0.0)
    {
        spec = pow(max(dot(viewDirection, reflectDirection), 0.0), material.shininess);
    }

    vec3 specular = specularStrength * spec * lightColor * material.specular;

    float attenuation = 1.0 / (constantAttenuation + linearAttenuation * distance + quadraticAttenuation * distance * distance);

    vec3 result = ambient + (diffuse + specular) * attenuation;

    if (flashlightOn)
    {
        vec3 spotLightDirection = normalize(spotPosition - worldPosition);

        vec3 directionToFragment = normalize(worldPosition - spotPosition);

        float spot = dot(normalize(spotDir), directionToFragment);

        if (spot > 0.99)
        {
            float spotDistance = length(spotPosition - worldPosition);

            float spotDiff = max(dot(normal, spotLightDirection), 0.0);

            vec3 spotDiffuse = diffuseStrength * spotDiff * lightColor * material.diffuse;

            vec3 spotReflectDirection = reflect(-spotLightDirection, normal);

            float spotSpec = 0.0;

            if (spotDiff > 0.0)
            {
                spotSpec = pow(max(dot(viewDirection, spotReflectDirection), 0.0), material.shininess);
            }

            vec3 spotSpecular = specularStrength * spotSpec * lightColor * material.specular;

            float spotAttenuation = 1.0 / (constantAttenuation + linearAttenuation * spotDistance + quadraticAttenuation * spotDistance * spotDistance);

            result += (spotDiffuse + spotSpecular) * spotAttenuation;
        }
    }

    FragColor = vec4(result, 1.0);
}
