#pragma once

#include "GameObject.h"

#include <vector>
#include <string>

class Scene
{
public:
   Scene();

   void Start();
   void Update(float delta);

   GameObject* CreateGameObject(const std::string& name = "GameObject");
   std::vector<GameObject>& GetAllGameObjects();

private:
   std::vector<GameObject> _gameObjects;
};
