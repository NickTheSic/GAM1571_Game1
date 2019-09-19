#version 120

uniform vec4 u_Color;

varying vec2 posit;

void main()
{

    gl_FragColor = vec4(posit.y, posit.x, u_Color.zw);

}