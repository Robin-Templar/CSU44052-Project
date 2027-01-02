
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "tree/tree.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <cmath>

const unsigned int WIDTH = 800;
const unsigned int HEIGHT = 600;

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        WIDTH, HEIGHT, "Main Window", NULL, NULL
    );

    if (!window)
    {
        std::cout << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialise GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, WIDTH, HEIGHT);

    glEnable(GL_DEPTH_TEST);

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    // Camera settings
    float cameraAngle = 45.0f;
    const float cameraRadius = 3.0f;
    const float cameraSpeed = glm::radians(960.0f); // degrees per second

    float lastFrame = 0.0f;

    // Projection matrix
    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        (float)WIDTH / (float)HEIGHT,
        0.1f,
        100.0f
    );

    {
        Tree tree;

        while (!glfwWindowShouldClose(window))
        {
            // Calculate time between frames
            float currentFrame = glfwGetTime();
            float deltaTime = currentFrame - lastFrame;
            lastFrame = currentFrame;

            // Camera controls
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            {
                cameraAngle -= cameraSpeed * deltaTime;
                std::cout << "Camera angle: " << cameraAngle << std::endl;
            }

            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            {
                cameraAngle += cameraSpeed * deltaTime;
            }

            // Calculate camera position
            glm::vec3 cameraPosition(
                sin(cameraAngle) * cameraRadius,
                0.0f,
                cos(cameraAngle) * cameraRadius
            );

            // Camera looks towards the origin
            glm::mat4 view = glm::lookAt(
                cameraPosition,
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(0.0f, 1.0f, 0.0f)
            );

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Draw scene using camera matrices
            tree.Draw(view, projection);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
