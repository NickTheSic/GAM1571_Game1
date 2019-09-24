#version 120

attribute vec2 a_Position;
attribute vec4 a_Color;

uniform float u_xOffset;
uniform float u_yOffset;

varying vec4 v_Col;

void main()
{
	vec2 pos = a_Position;

	pos.x = a_Position.x - u_xOffset;
	pos.y = a_Position.y - u_yOffset;

    gl_Position = vec4( pos, 0, 1 );

	v_Col = a_Color;
}