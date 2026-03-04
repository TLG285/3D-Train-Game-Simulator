#version 330

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inTexCoord;
layout(location = 3) in vec3 inColor;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform vec3 u_TargetColor;
uniform float u_GameTime;   

out vec3 frag_color;

void main()
{
    // Impartim timpul la 60.0 ca sa obtinem valori intre 0 si 1
    float factor = u_GameTime / 60.0;
    // Ne asiguram ca nu depaseste limitele (clamp intre 0 si 1)
    factor = clamp(factor, 0.0, 1.0);
    // Mixam intre Negru si Rosu
    vec3 black = vec3(0.0, 0.0, 0.0);
    frag_color = mix(black, u_TargetColor, factor);
    // Pozitia
    gl_Position = Projection * View * Model * vec4(inPosition, 1.0);
}