#include "Shader.h"

#include <cerrno>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <cassert>
#include <string>
#include <fstream>
#include <sstream>

bool Shader::Load(Shader::Type type, const char* path)
{
   std::string shaderCodeString;
   std::ifstream shaderFile;

   shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
   try
   {
      shaderFile.open(path);

      std::stringstream shaderStream;
      shaderStream << shaderFile.rdbuf();

      shaderFile.close();
      shaderCodeString = shaderStream.str();
   }
   catch (std::ifstream::failure e)
   {
      int err = errno;
      std::cerr << "SHADER::LOAD FAILED_TO_READ_FILE\n"
         << "   Path: " << std::filesystem::absolute(path).string() << "\n"
         << "   " << std::strerror(err) << "\n"
         << "   " << e.what() << std::endl;
      return false;
   }

   const char* shaderCode = shaderCodeString.c_str();

   int success;
   char infoLog[512];

   GLuint* handle = GetShaderHandle(type);
   *handle = glCreateShader(type);
   glShaderSource(*handle, 1, &shaderCode, NULL);
   glCompileShader(*handle);
   glGetShaderiv(*handle, GL_COMPILE_STATUS, &success);

   if (!success)
   {
      glGetShaderInfoLog(*handle, 512, NULL, infoLog);
      std::cerr << "SHADER::LOAD COMPILATION_FAILED\n" 
         << "   " << infoLog << std::endl;
      return false;
   }

   return true;
}

bool Shader::Build()
{
   _handle = glCreateProgram();
   
   for (int i = 0; i < SHADER_COUNT; ++i)
   {
      if (_shaderHandles[i] != 0)
      {
         glAttachShader(_handle, _shaderHandles[i]);
         glDeleteShader(_shaderHandles[i]);
         _shaderHandles[i] = 0;
      }
   }

   int success;
   char infoLog[512];

   glLinkProgram(_handle);
   glGetProgramiv(_handle, GL_LINK_STATUS, &success);

   if (!success)
   {
      glGetProgramInfoLog(_handle, 512, NULL, infoLog);
      std::cerr << "SHADER::BUILD LINKING_FAILED\n"
         << "   " << infoLog << std::endl;
      return false;
   }

   return true;
}

void Shader::Use()
{
   glUseProgram(_handle);
}

GLuint* Shader::GetShaderHandle(Shader::Type type)
{
   switch (type)
   {
      case VertexShader:
         return _shaderHandles;
      case FragmentShader:
         return _shaderHandles + 1;
      default:
         return 0;
   }
}
