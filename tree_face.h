#define TREE_FACE_H

#include <glad/gl.h>

class Tree_Face{

    public:
        Tree_Face();
        ~Tree_Face();
        void Draw();

    private:
        GLuint VAO;
        GLuint VBO;
};