#version 120

varying vec4 v_Col;

uniform vec3 iResolution;

void main()
{
    //gl_FragColor = v_Col;

	gl_FragColor = vec4(0,0,0,1);

	if (gl_FragCoord.x < (iResolution.x / 2))
	{
		gl_FragColor.r = 1;
	}

	else
	{
		gl_FragColor.g = 1;
	}

}