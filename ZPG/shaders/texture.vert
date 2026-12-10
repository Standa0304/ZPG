#version 330 core

layout (location = 0) in vec3 vertexPosition;
layout (location = 1) in vec3 vertexNormal;
layout (location = 2) in vec2 vertexUV;
layout (location = 3) in vec4 instanceMatrix0;
layout (location = 4) in vec4 instanceMatrix1;
layout (location = 5) in vec4 instanceMatrix2;
layout (location = 6) in vec4 instanceMatrix3;

uniform bool useInstancing;
out vec2 uv;
out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main()
{
    mat4 finalModelMatrix = modelMatrix;

    if (useInstancing)
    {
        finalModelMatrix = mat4(instanceMatrix0, instanceMatrix1, instanceMatrix2, instanceMatrix3);
    }

    vec4 worldPos = finalModelMatrix * vec4(vertexPosition, 1.0);
    worldPosition = worldPos.xyz;

    mat3 normalMatrix = transpose(inverse(mat3(finalModelMatrix)));
    worldNormal = normalize(normalMatrix * vertexNormal);

    uv = vertexUV;

    gl_Position = projectionMatrix * viewMatrix * worldPos;
}
