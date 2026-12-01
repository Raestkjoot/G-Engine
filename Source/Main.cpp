#include "Window.h"

#include <glad/gl.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <iostream>

#include "Shader.h"
#include "Mesh.h"

int main()
{
   Window* window = new Window(800, 600, "Engine");

   Shader shader;
   shader.Load(Shader::Type::VertexShader, "Assets/Shaders/basic.vert");
   shader.Load(Shader::Type::FragmentShader, "Assets/Shaders/basic.frag");
   shader.Build();

   std::vector<float> verts =
   {
      -0.5f, -0.5f, 0.0f,
      0.5f, -0.5f, 0.0f,
      0.0f, 0.5f, 0.0f
   };

   Mesh triangle(verts, {3});

   // Setup Dear ImGui
   IMGUI_CHECKVERSION();
   ImGui::CreateContext();
   ImGuiIO& io = ImGui::GetIO();
   io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
   io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
   io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

   ImGui_ImplGlfw_InitForOpenGL(window->GetInternalWindow(), true);
   ImGui_ImplOpenGL3_Init();

   // ___UPDATE___
   while (!window->ShouldClose())
   {
      window->Update();

      // ImGui new frame
      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplGlfw_NewFrame();
      ImGui::NewFrame();
      ImGui::ShowDemoWindow();

      glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      shader.Use();
      triangle.Draw();

      ImGui::Render();
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
   }
}
