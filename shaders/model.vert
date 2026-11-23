#version 450
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 0) out vec3 vertexColor;
layout(push_constant) uniform Matrices { mat4 mvp; } matrices;
void main() {
    gl_Position = matrices.mvp * vec4(position, 1.0);
    // Existing CPU projection uses OpenGL NDC depth and Y-up screen coordinates.
    gl_Position.z = 0.5 * (gl_Position.z + gl_Position.w);
    gl_Position.y = -gl_Position.y;
    vertexColor = color;
}
