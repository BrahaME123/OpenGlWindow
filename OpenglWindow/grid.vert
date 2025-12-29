#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 MVP;
out vec3 WorldPos;

void main()
{
	WorldPos = aPos;
	gl_Position = MVP * vec4(aPos,1.0);

}