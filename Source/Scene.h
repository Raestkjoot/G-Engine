#pragma once

#include "GameObject.h"

#include <vector>
#include <string>

class Scene
{
public:
   void Start();
   void Update(float delta);
   
   GameObject* CreateGameObject(const std::string& name = "GameObject");
   std::vector<GameObject> GetAllGameObjects() const;

private:
   std::vector<GameObject> _gameObjects;
};
