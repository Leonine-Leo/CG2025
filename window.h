#pragma once
#include <GLFW/glfw3.h>
//same as the lab + anti aliasing
inline void framebuffer_size_callback(GLFWwindow* window, int w, int h)
{
    glViewport(0, 0, w, h);
}


inline GLFWwindow* CreateWindow123(int w, int h, const char* title)
{
    //initialize GLFW
    glfwInit();
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return nullptr;
    }
    //Set the version of OpenGL to 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    //Set the profile of OpenGL to core, means we are using modern OpenGL
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //anti-aliasing
    glfwWindowHint(GLFW_SAMPLES, 64);
    //Create a window
    GLFWwindow* window = glfwCreateWindow(w, h, title, NULL, NULL);
    if (window == nullptr) {
        std::cout << "Failed to create GLFW window" << std::endl;
    }
    //Make the window's context the current context
    glfwMakeContextCurrent(window);
    //change the viewport size when the window is resized
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    return window;
}