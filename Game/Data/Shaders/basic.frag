#version 120

uniform vec4 u_Color;

uniform float u_xOffset;

varying vec2 posit;

void main()
{

    gl_FragColor = vec4(posit.y + u_xOffset, posit.x - u_xOffset, u_Color.zw);

}