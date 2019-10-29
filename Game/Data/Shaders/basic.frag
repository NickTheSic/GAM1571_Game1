#version 120

uniform sampler2D u_Texture;

varying vec4 v_Col;
varying vec2 v_UV;

uniform vec3 iResolution;

void main()
{
//Still using the color for my game.  The Texture is qorking relatively well
    gl_FragColor = vec4(v_UV, 0, 1);
	//gl_FragColor = texture2D(u_Texture, v_UV);
}