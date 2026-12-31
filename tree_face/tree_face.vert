#version 330 core

layout (location = 0) in vec2 aPos;
uniform mat4 model;

void main(){
    gl_position = model * vec4(apos, 0, 1.0);
}