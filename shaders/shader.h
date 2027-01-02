#pragma once

#define SHADER_H

#include <glad/gl.h>
#include <string>

class Shader{

    public:
        GLuint ID;
        Shader(const char* vertexPath, const char* fragmentPath);
        
        void use() const;
        void setMat4(const std::string& name, const float* value) const;
        void setVec3(const std::string &name, float x, float y, float z) const;

        ~Shader();

};