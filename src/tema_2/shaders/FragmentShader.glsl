#version 330

in vec3 frag_color;

layout(location = 0) out vec4 out_color;

uniform vec3 u_TargetColor;
uniform float u_MixFactor;

void main()
{
    vec3 final_color = mix(frag_color, u_TargetColor, u_MixFactor);
    out_color = vec4(final_color, 1);
}