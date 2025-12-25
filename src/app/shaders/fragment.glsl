#version 330 core
in vec2 fragCoord;
out vec4 FragColor;

uniform vec2 center;
uniform float zoom;
uniform int maxIterations;
uniform float time;
uniform vec2 resolution;

void main() {
    vec2 c = fragCoord * zoom + center;
    vec2 z = vec2(0.0, 0.0);
    int iter = 0;

    for (int i = 0; i < maxIterations; i++) {
        float x = z.x * z.x - z.y * z.y + c.x;
        float y = 2.0 * z.x * z.y + c.y;
        z = vec2(x, y);

        if (z.x * z.x + z.y * z.y > 4.0) {
            iter = i;
            break;
        }
    }

    if (iter == 0) {
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
    } else {
        float t = float(iter) / float(maxIterations);
        vec3 color = vec3(t * 2.0, t * t, sqrt(t));

        color.r *= 0.5 + 0.5 * sin(time * 0.5);
        color.g *= 0.5 + 0.5 * sin(time * 0.7);
        color.b *= 0.5 + 0.5 * sin(time * 0.9);

        FragColor = vec4(color, 1.0);
    }
}