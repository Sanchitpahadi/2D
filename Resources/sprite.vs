#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProj;

uniform bool uFlipX;
uniform bool uFlipY;
uniform vec2 uUvMin;
uniform vec2 uUvMax;

void main()
{
    vec2 uv = aTexCoord;
    if (uFlipX) uv.x = 1.0 - uv.x;
    if (uFlipY) uv.y = 1.0 - uv.y;

    TexCoord = mix(uUvMin, uUvMax, uv);

    gl_Position = uProj * uView * uModel * vec4(aPos, 1.0);
}
