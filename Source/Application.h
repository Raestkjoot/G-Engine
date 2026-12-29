#pragma once

class Window;
class Scene;

class Application
{
public:
   Application();

   void Run();

private:
   Window* _window = nullptr;
   Scene* _scene = nullptr;
};
