#pragma once

class Window;

class Editor
{
public:
   Editor(Window* window);
   
   void Update();

private:
   void MainMenuBar();
   void ImGuiDemo();
};
