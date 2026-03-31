#version 150

in vec4 vColor;
out vec4 outputColor;

uniform sampler2D smokeTex;

void main() {
    vec2 uv = gl_PointCoord;
    vec4 tex = texture(smokeTex, uv);

    // combine alpha from texture and particle
    float alpha = tex.a * vColor.a;
    if (alpha < 0.01) discard;

    // simplest: just use the texture color
    vec3 color = tex.rgb;

    // if your texture is grayscale, you can tint:
    // vec3 color = tex.rgb * vec3(0.8); // light gray

    outputColor = vec4(color, alpha);
}
