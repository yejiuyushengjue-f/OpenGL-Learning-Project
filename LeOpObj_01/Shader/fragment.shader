#version 330 core

out vec4 FragColor;

in vec4 vertexColor;
in vec3 ourColor;
in vec3 ourVertex;
in vec2 TexCoord;

uniform vec4 addColor;
uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float mixValue;

void main()
{
	vec4 Color = vec4(ourColor.x + addColor.x, ourColor.y + addColor.y, ourColor.z + addColor.z, 1.0f);
	FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), mixValue) * Color;
}