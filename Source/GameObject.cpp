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
