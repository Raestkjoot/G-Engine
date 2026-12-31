#include "Editor.h"

#include "Application.h"
#include "Window.h"
#include "Scene.h"
#include "Framebuffer.h"
#include "GameObject.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>

Editor::Editor(Window* window, Application* application)
   : _application(application)
{
   // Setup Dear ImGui
   IMGUI_CHECKVERSION();
   ImGui::CreateContext();
   ImGuiIO& io = ImGui::GetIO();
   io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
   io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

   ImGui_ImplGlfw_InitForOpenGL(window->GetInternalWindow(), true);
   ImGui_ImplOpenGL3_Init();

   _sceneFbo = new Framebuffer(360, 480);
}

void Editor::BeginFrame()
{
      // ImGui new frame
      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplGlfw_NewFrame();
      ImGui::NewFrame();
      ImGui::DockSpaceOverViewport();

      SceneBeginFrame();
}

void Editor::EndFrame()
{
   SceneEndFrame();
   MainMenuBar();
   Hierarchy();

   // ImGuiDemo();

   // Render ImGui
   ImGui::Render();
   ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Editor::MainMenuBar()
{
   ImGui::BeginMainMenuBar();
   if (ImGui::BeginMenu("File"))
   {
      if (ImGui::MenuItem("Save scene as..."))
      {
         std::cout << "Save scene as triggered" << std::endl;
      }

      ImGui::EndMenu();
   }
   if (ImGui::BeginMenu("GameObject"))
   {
      if (ImGui::MenuItem("Create New GameObject"))
      {
         GameObject* go = _application->GetScene()->CreateGameObject();
         std::cout << "Created new game object: " << go->GetName() << " - " << go->GetId() << std::endl;
      }

      ImGui::EndMenu();
   }

   ImGui::EndMainMenuBar();
}

void Editor::Hierarchy()
{
   if (ImGui::Begin("Hierarchy"))
   {
      auto& gameObjects = _application->GetScene()->GetAllGameObjects();

      for (auto& go : gameObjects)
      {
         if (go.GetParent() == nullptr)
         {
            DisplayHierarchyTreeRecursive(&go);
         }
      }

      /*
      for (int i = 0; i < gameObjects.size(); ++i)
      {
         ImGui::PushID(i);
         if (ImGui::Selectable(gameObjects[i].GetName().c_str(), _selectedEntity == gameObjects[i].GetId()))
         {
            _selectedEntity = gameObjects[i].GetId();
         }
         ImGui::PopID();
      }
      */

      ImGui::End();
   }
}

void Editor::DisplayHierarchyTreeRecursive(GameObject* go)
{
   ImGui::PushID(go);
   if (ImGui::TreeNode(go->GetName().c_str()))
   {
      for (const auto child : go->GetChildren())
      {
            DisplayHierarchyTreeRecursive(child);
      }
      ImGui::TreePop();
   }
   ImGui::PopID();
}

void Editor::SceneBeginFrame()
{
   if (ImGui::Begin("Scene"))
   {
      ImVec2 avail = ImGui::GetContentRegionAvail();
      _sceneFbo->Resize((int)avail.x, (int)avail.y);

      ImGui::Image(
         (ImTextureID)_sceneFbo->GetFrameTexture(),
         avail,
         ImVec2(0, 1),
         ImVec2(1, 0)
      );
   }

   ImGui::End();

   _sceneFbo->Bind();
}

void Editor::SceneEndFrame()
{
   _sceneFbo->Unbind();
}

void Editor::ImGuiDemo()
{
      ImGui::ShowDemoWindow();
}
