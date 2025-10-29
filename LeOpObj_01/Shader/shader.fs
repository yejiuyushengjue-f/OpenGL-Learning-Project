#version 330 core

out vec4 FragColor;

in vec4 vertexColor;
in vec3 ourColor;
in vec3 ourVertex;

uniform vec4 addColor;

void main()
{
	FragColor = vec4(ourColor.x + addColor.x, ourColor.y + addColor.y, ourColor.z + addColor.z, 1.0f);
}