#include "shader.h"

#include <fstream>
#include <iostream>
#include <sstream>

Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    std::string vertexCode;
    std::string fragmentCode;

    std::ifstream vShaderFile(vertexPath);
    std::ifstream fShaderFile(fragmentPath);

    // Check that both files opened successfully
    if (!vShaderFile.is_open())
    {
        std::cerr << "ERROR: Cannot open vertex shader: "
                  << vertexPath << std::endl;
        ID = 0;
        return;
    }

    if (!fShaderFile.is_open())
    {
        std::cerr << "ERROR: Cannot open fragment shader: "
                  << fragmentPath << std::endl;
        ID = 0;
        return;
    }

    std::stringstream vStream;
    std::stringstream fStream;

    vStream << vShaderFile.rdbuf();
    fStream << fShaderFile.rdbuf();

    vertexCode = vStream.str();
    fragmentCode = fStream.str();

    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    GLint success;
    GLchar infoLog[1024];

    // Compile vertex shader
    GLuint vertex = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertex, 1, &vShaderCode, NULL);
    glCompileShader(vertex);

    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(vertex, 1024, NULL, infoLog);
        std::cerr << "VERTEX SHADER COMPILATION FAILED:\n"
                  << infoLog << std::endl;
    }

    // Compile fragment shader
    GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);

    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(fragment, 1024, NULL, infoLog);
        std::cerr << "FRAGMENT SHADER COMPILATION FAILED:\n"
                  << infoLog << std::endl;
    }

    // Link shader program
    ID = glCreateProgram();

    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);

    glLinkProgram(ID);

    glGetProgramiv(ID, GL_LINK_STATUS, &success);

    if (!success)
    {
        glGetProgramInfoLog(ID, 1024, NULL, infoLog);
        std::cerr << "SHADER LINKING FAILED:\n"
                  << infoLog << std::endl;
    }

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

    if (location == -1)
        {
            std::cout << "Uniform not found: " << name << std::endl;
            return;
        }

    glUniform3f(location, x, y, z);
}

Shader::~Shader()
{
    glDeleteProgram(ID);
}
