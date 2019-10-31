#version 120

uniform sampler2D u_Texture1;
uniform sampler2D u_Texture2;

varying vec4 v_Col;
varying vec2 v_UV;

uniform vec3 iResolution;

void main()
{

    //gl_FragColor = vec4(v_UV, 0, 1);

	if (v_UV.x < 0.5f)
		gl_FragColor = texture2D(u_Texture1, v_UV);
	else
		gl_FragColor = texture2D(u_Texture2, v_UV);
}