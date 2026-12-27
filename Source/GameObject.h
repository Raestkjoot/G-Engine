#pragma once

#include <string>

class GameObject
{
public:
   GameObject();
   GameObject(std::string name);

   std::string GetName() const;
   unsigned int GetID() const;

private:
   std::string _name;
   unsigned int _id;
};
