#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform vec4 uColor;
uniform sampler2D uTexture;
uniform bool uUseTexture;
uniform float uTilingFactor;

void main()
{
    vec4 texColor = uUseTexture ? texture(uTexture, TexCoord * uTilingFactor) : vec4(1.0);
    vec4 finalColor = uColor * texColor;

    if (finalColor.a < 0.01)
        discard;

    FragColor = finalColor;
}
