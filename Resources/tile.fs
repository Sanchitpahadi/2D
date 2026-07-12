#version 330 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D uTexture;
uniform int uType;

void main()
{
    vec4 texColor = texture(uTexture, TexCoord);

    if (uType == 1)
        FragColor = texColor; // normal
    else if (uType == 2)
        FragColor = texColor * vec4(0.5, 1.0, 0.5, 1.0); // green tint
    else if (uType == 3)
        FragColor = texColor * vec4(0.5, 0.5, 1.0, 1.0); // blue tint
    else
        FragColor = texColor;
}