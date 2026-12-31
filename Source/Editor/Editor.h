#pragma once

class Window;
class Framebuffer;
class Application;
class GameObject;

class Editor
{
public:
   Editor(Window* window, Application* application);
   
   void BeginFrame();
   void EndFrame();

private:
   void MainMenuBar();
   void Hierarchy();
   void SceneBeginFrame();
   void SceneEndFrame();
   void ImGuiDemo();

   void DisplayHierarchyTreeRecursive(GameObject* go);

   Application* _application = nullptr;
   Framebuffer* _sceneFbo = nullptr;
   unsigned int _selectedEntity = 0u;
};
