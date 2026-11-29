#pragma once

#include <glm/glm.hpp>
#include <glad/gl.h>

#include <string>

class Shader
{
public:
   enum Type : GLenum
   {
      VertexShader = GL_VERTEX_SHADER,
      FragmentShader = GL_FRAGMENT_SHADER
   };

   bool Load(Shader::Type type, const char* path);
   bool Build();
   void Use();

private:
   GLuint* GetShaderHandle(Shader::Type type);
   GLuint _handle;

   static constexpr int SHADER_COUNT = 2;
   GLuint _shaderHandles[SHADER_COUNT] = {};
};
