#define TREE_FACE_H

#include <glad/gl.h>
#include <glm/glm.hpp>
#include "../shaders/shader.h"

class Tree_Face{

    public:
        Tree_Face();
        ~Tree_Face();
        void Draw();
        void Draw(const Shader& shader, const glm::mat4& model);

    private:
        GLuint VAO;
        GLuint VBO;
        Shader* faceShader;
};