#version 330 core

out vec4 FragColor;

uniform int uType;

void main()
{
    if (uType == 1)
        FragColor = vec4(0.2, 0.8, 0.2, 1.0); // green (grass)
    else if (uType == 2)
        FragColor = vec4(0.2, 0.2, 0.8, 1.0); // blue (water)
    else if (uType == 3)
        FragColor = vec4(0.8, 0.8, 0.2, 1.0); // yellow (sand)
    else
        FragColor = vec4(1.0, 0.0, 1.0, 1.0); // purple (error)
}