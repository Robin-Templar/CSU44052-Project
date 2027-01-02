
#ifndef TREE_H
#define TREE_H

#include "../tree_face/tree_face.h"
#include "../shaders/shader.h"

#include <glm/glm.hpp>

class Tree{
public:
    Tree();
    ~Tree();

    void Draw(const glm::mat4& view, const glm::mat4& projection);

private:
    Tree_Face face;
    Shader treeShader;
};

#endif
