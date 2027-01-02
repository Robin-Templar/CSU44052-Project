#include "tree.h"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

Tree::Tree():treeShader("tree/tree.vert", "tree/tree.frag"){
}

Tree::~Tree() = default;

void Tree::Draw(const glm::mat4& view, const glm::mat4& projection){
    treeShader.use();

    //Diagnostic
    GLint location = glGetUniformLocation(
    treeShader.ID, "objectColor"
    );

    std::cout << "objectColor location: " << location << std::endl;

    treeShader.setMat4("view", &view[0][0]);
    treeShader.setMat4("projection", &projection[0][0]);

    //Face 1
    glm::mat4 model1(1.0f);
    model1 = glm::rotate(model1, glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    //Red for diagnostics
    treeShader.setVec3("objectColor", 1.0f, 0.0f, 0.0f);

    face.Draw(treeShader, model1);

    //Face 2
    glm::mat4 model2(1.0f);
    model2 = glm::rotate(model2, glm::radians(-45.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    //Blue for diagnostics
    treeShader.setVec3("objectColor", 0.0f, 0.0f, 1.0f);

    face.Draw(treeShader, model2);
}