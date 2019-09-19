#version 120

attribute vec2 a_Position;

uniform float u_xOffset;

varying vec2 posit;

void main()
{
	vec2 pos;

	posit = a_Position;

	pos.x = a_Position.x - u_xOffset;
	pos.y = a_Position.y;
    gl_Position = vec4( pos, 0, 1 );
}