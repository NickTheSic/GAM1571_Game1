#version 120

varying vec4 v_Col;

uniform vec3 iResolution;

void main()
{
    gl_FragColor = v_Col;
}