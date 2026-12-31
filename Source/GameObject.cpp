#include "GameObject.h"

GameObject::GameObject(std::string name)
   : _id(NextId()), _name(name)
{}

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

void GameObject::SetParent(GameObject* parent)
{
   if (parent == _parent) return;

   if (_parent != nullptr)
   {
      std::erase(_parent->_children, this);
   }

   if (parent != nullptr)
   {
      parent->_children.push_back(this);
   }

   _parent = parent;
}

std::vector<GameObject*> GameObject::GetChildren() const
{
   return _children;
}
