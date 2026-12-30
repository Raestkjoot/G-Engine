#pragma once

#include <string>
#include <vector>

class GameObject
{
public:
   static GameObject* CreateGameObject(GameObject* parent = nullptr)
   {
   }

   GameObject* CreateGameObject();

   void Start();
   void Update(float delta);

   std::string GetName() const;
   unsigned int GetId() const;
   GameObject* GetRoot() const;
   GameObject* GetParent() const;
   void Unparent();
   void SetParent(GameObject* parent);

private:
   GameObject(GameObject* parent, std::string name = "GameObject");

   static unsigned int NextId()
   {
      static unsigned int counter = 1;
      return counter++;
   }

   std::string _name;
   // TODO: Currently id is just a static counter. In the future we probably want to assign
   // some bits to versioning and make sure it works with assets and between startups (since
   // currently the counter is assigned 1 on startup)
   const unsigned int _id;

   GameObject* _parent;
   std::vector<GameObject*> _children;
};
