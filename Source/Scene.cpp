#include "Scene.h"

void Scene::Start()
{
   // TODO: Iterate over gameObjects and call Start on them
}

void Scene::Update(float delta)
{
   // TODO: Iterate over gameObjects and update them
}

GameObject* Scene::CreateGameObject(const std::string& name)
{
   return &_gameObjects.emplace_back(name);
}

std::vector<GameObject>& Scene::GetAllGameObjects()
{
   return _gameObjects;
}
