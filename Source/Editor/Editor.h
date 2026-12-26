#pragma once

class Window;
class Framebuffer;

class Editor
{
public:
   Editor(Window* window);
   
   void BeginFrame();
   void EndFrame();

private:
   void MainMenuBar();
   void SceneBeginFrame();
   void SceneEndFrame();
   void ImGuiDemo();

   Framebuffer* _sceneFbo = nullptr;
   unsigned int _selectedEntity = 0u;
};
