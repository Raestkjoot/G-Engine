#include "Application.h"

#include <glad/gl.h>

#include <iostream>

#include "Shader.h"
#include "Mesh.h"
#include "Editor/Editor.h"
#include "Scene.h"
#include "Window.h"

Application::Application()
   : _window(new Window(800, 600, "G-Engine")), _scene(new Scene())
{
}

void Application::Run()
{
   Shader shader;
   shader.Load(Shader::Type::VertexShader, "Assets/Shaders/basic.vert");
   shader.Load(Shader::Type::FragmentShader, "Assets/Shaders/basic.frag");
   shader.Build();

   Editor editor(_window);

   _scene->CreateGameObject();
   std::cout << "scene game object : " << _scene->GetAllGameObjects()[0].GetName() << std::endl;

   std::vector<float> verts =
   {
      -0.5f, -0.5f, 0.0f,
      0.5f, -0.5f, 0.0f,
      0.0f, 0.5f, 0.0f
   };

   Mesh triangle(verts, {3});

   // ___UPDATE___
   while (!_window->ShouldClose())
   {
      _window->Update();
      glClearColor(0.0f, 0.1f, 0.1f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      editor.BeginFrame();

      glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);
      shader.Use();
      triangle.Draw();

      editor.EndFrame();
   }
}
