#include "shader.h"

#include <fstream>
#include <iostream>
#include <sstream>

Shader::Shader(const char* vertexPath, const char* fragmentPath){

    std::string vertexCode;
    std::string fragmentCode;

    std::ifstream vShaderFile(vertexPath);
    std::ifstream fShaderFile(fragmentPath);

    std::stringstream vStream;
    std::stringstream fStream;

    vStream << vShaderFile.rdbuf();
    fStream << fShaderFile.rdbuf();

    vertexCode = vStream.str();
    fragmentCode = fStream.str();

    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    GLuint vertex = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertex, 1, &vShaderCode, NULL);
    glCompileShader(vertex);

    GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);

    ID = glCreateProgram();

    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);

    glLinkProgram(ID);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

void Shader::use() const
{
    glUseProgram(ID);
}

void Shader::setMat4(const std::string& name,
                     const float* value) const
{
    GLint location = glGetUniformLocation(
        ID, name.c_str()
    );

    glUniformMatrix4fv(
        location,
        1,
        GL_FALSE,
        value
    );
}

void Shader::setVec3(const std::string& name,
                     float x, float y, float z) const
{
    GLint location = glGetUniformLocation(
        ID, name.c_str()
    );

    glUniform3f(location, x, y, z);
}

Shader::~Shader()
{
    glDeleteProgram(ID);
}
