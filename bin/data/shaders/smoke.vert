#version 150

uniform mat4 modelViewProjectionMatrix;

in vec4 position;
in vec4 color;

out vec4 vColor;

void main() {
    vColor = color;
    gl_Position = modelViewProjectionMatrix * position;

    float baseSize = 40.0;
    gl_PointSize = baseSize * color.a;  // size scales with alpha
}
