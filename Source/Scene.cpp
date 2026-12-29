#include "Scene.h"

void Scene::Start()
{
}

void Scene::Update(float delta)
{
}

GameObject* Scene::CreateGameObject(const std::string& name)
{
   return &_gameObjects.emplace_back(name);
}

std::vector<GameObject> Scene::GetAllGameObjects() const
{
   return _gameObjects;
}
