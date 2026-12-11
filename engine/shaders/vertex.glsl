#version 410 core

layout (location = 0) in vec3 i_vertex_position;
layout (location = 1) in vec3 i_vertex_color;

out vec3 o_vertex_color;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(i_vertex_position, 1.0f);
    o_vertex_color = i_vertex_color;
}
