#include "tree_face.h"

Tree_Face::Tree_Face(){

    faceShader = new Shader("tree_face/tree_face.vert", "tree_face/tree_face.frag");

    float vertices[]{

        -0.05f,  0.5f,
         0.05f,  0.5f,
        -0.05f, -0.5f,

        -0.05f, -0.5f,
         0.05f,  0.5f,
         0.05f, -0.5f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

}

void Tree_Face::Draw(const glm::mat4& model){
    faceShader->use();

    faceShader->setMat4("model", &model[0][0]);

    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
}

Tree_Face::~Tree_Face()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    delete faceShader;
}
