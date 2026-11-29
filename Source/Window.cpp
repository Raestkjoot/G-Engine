#include "Window.h"

#include <glad/gl.h>
#include <glfw/glfw3.h>

#include <iostream>
#include <string.h>

Window::Window(int width, int height, const char* title)
{
   glfwInit();
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
   glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

   _window = glfwCreateWindow(width, height, title, NULL, NULL);
   if (_window == NULL)
   {
      std::cout << "Failed to create GLFW window" << std::endl;
      glfwTerminate();
      return;
   }
   glfwMakeContextCurrent(_window);
   glfwSetFramebufferSizeCallback(_window, FramebufferResizeCallback);

   // GLAD
   if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
   {
      std::cout << "Failed to initialize GLAD" << std::endl;
   }
}

bool Window::ShouldClose() const
{
   return glfwWindowShouldClose(_window);
}

void Window::Update()
{
   glfwSwapBuffers(_window);
   glfwPollEvents();
}

void Window::FramebufferResizeCallback(GLFWwindow* window, int width, int height)
{
   glViewport(0, 0, width, height);
}
