#version 120

attribute vec2 a_Position;
attribute vec4 a_Color;
attribute vec2 a_UV;

uniform vec2 u_Position; //Objects position
uniform vec2 u_ObjectScale; // Objects scale
uniform vec2 u_WorldTranslation; //0,0 in the world
uniform vec2 u_ViewTranslation; //Where the camera at Pboy
uniform vec2 u_ProjectionScale; //This scales the object based on the camera?

varying vec4 v_Col;
varying vec2 v_UV;

void main()
{
	vec2 pos = a_Position;

	//pos.y = (a_Position.y + u_Position.y + u_ViewTranslation.y);
	//pos.x = (a_Position.x + u_Position.x + u_ViewTranslation.x);

	pos *= u_ObjectScale;

	pos += u_Position;

	pos -= u_WorldTranslation;

	pos += u_ViewTranslation;

	pos /= u_ProjectionScale;

    gl_Position = vec4( pos, 0, 1 );

	v_Col = a_Color;
	v_UV = a_UV;
}