#version 120

attribute vec2 a_Position;
attribute vec4 a_Color;
attribute vec2 a_UV;

uniform vec2 u_Position;

uniform vec2 u_WorldTranslation;
uniform vec2 u_ViewTranslation;
uniform vec2 u_ProjectionScale; //It makes sense for this to be a vec2 and I scale the projection by the x and y of the camera

varying vec4 v_Col;
varying vec2 v_UV;

void main()
{
	vec2 pos = a_Position;

	pos.x = a_Position.x + u_Position.x + u_ViewTranslation.x;
	pos.y = a_Position.y + u_Position.y + u_ViewTranslation.y;

	pos.x /= u_ProjectionScale.x;
	pos.y /= u_ProjectionScale.y;

    gl_Position = vec4( pos, 0, 1 );

	v_Col = a_Color;
	v_UV = a_UV;
}