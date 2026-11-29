#include "Window.h"

#include <glad/gl.h>
#include <iostream>

#include "Shader.h"

int main()
{
   Window* window = new Window(800, 600, "Engine");

   Shader shader;
   shader.Load(Shader::Type::VertexShader, "Assets/Shaders/basic.vert");
   shader.Load(Shader::Type::FragmentShader, "Assets/Shaders/basic.frag");
   shader.Build();

   // TRIANGLE
   float vertices[] =
   {
      -0.5f, -0.5f, 0.0f,
      0.5f, -0.5f, 0.0f,
      0.0f, 0.5f, 0.0f
   };

   unsigned int vbo;
   glGenBuffers(1, &vbo);
   glBindBuffer(GL_ARRAY_BUFFER, vbo);
   glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

   unsigned int vao;
   glGenVertexArrays(1, &vao);
   glBindVertexArray(vao);
   glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
   glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
   glEnableVertexAttribArray(0);

   // ___UPDATE___
   while (!window->ShouldClose())
   {
      window->Update();

      glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      shader.Use();
      glBindVertexArray(vao);

      glDrawArrays(GL_TRIANGLES, 0, 3);
   }
}
