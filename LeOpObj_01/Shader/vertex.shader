#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec2 aTexCoord;

uniform float xOffset;
uniform mat4 transform;

out vec4 vertexColor;
out vec3 ourColor;
out vec3 ourVertex;
out vec2 TexCoord;

void main()
{
	vec3 Pos = vec3(aPos.x + xOffset, aPos.y, aPos.z);
	gl_Position = transform * vec4(Pos,1.0f);
	ourColor = aColor;
	ourVertex = aPos;
	TexCoord = aTexCoord;
}