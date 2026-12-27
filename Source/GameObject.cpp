#include "GameObject.h"

GameObject::GameObject()
{
   // TODO: Optimize string allocation?
   GameObject("GameObject");
}

GameObject::GameObject(std::string name)
{
   _name = name;
   // TODO: Set _id to some value. Use tombstoning and stuff
   //       Time to read up on EnTT again
}

std::string GameObject::GetName() const
{
   return _name;
}

unsigned int GameObject::GetID() const
{
   return _id;
}
