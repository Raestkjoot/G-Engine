#include "GameObject.h"

GameObject::GameObject(GameObject* parent, std::string name)
   : _id(NextId()), _name(name), _parent(parent)
{
   if (_parent == nullptr)
   {
      // TODO: Add to application's list of root gameObjects.
   }
}

GameObject* GameObject::CreateGameObject()
{
   GameObject(GetRoot());
}

void GameObject::Start()
{
   // TODO: Implement start

   for (const auto& child : _children)
   {
      child.Start();
   }
}

void GameObject::Update()
{
   // TODO: Implement update

   for (const auto& child : _children)
   {
      child.Update();
   }
}

std::string GameObject::GetName() const
{
   return _name;
}

unsigned int GameObject::GetId() const
{
   return _id;
}

GameObject* GameObject::GetParent() const
{
   return _parent;
}

GameObject* GameObject::GetRoot() const
{
   GameObject* root = this;

   while (root.GetParent() != nullptr)
   {
      root = root.GetParent();
   }

   return root;
}

void GameObject::Unparent()
{
   if (_parent == nullptr)
   {
      return;
   }

   _parent = GetRoot();
}

void GameObject::SetParent(GameObject* parent)
{
   if (parent == nullptr)
   {
      std::cerr << "Parent can not be nullptr, did you mean to unparent or to create a root gameObject?" << std::endl;
      return;
   }

   _parent = parent;
}

