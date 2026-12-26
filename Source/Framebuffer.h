#pragma once

#include <glad/gl.h>

class Framebuffer
{
public:
   Framebuffer(int width, int height);
   ~Framebuffer();

   Framebuffer(const Framebuffer&) = delete;
   Framebuffer& operator=(const Framebuffer&) = delete;
   Framebuffer(Framebuffer&& other) noexcept;
   Framebuffer& operator=(Framebuffer&& other) noexcept;

   void Bind() const;
   static void Unbind();

   void Resize(int width, int height);

   int GetWidth() const;
   int GetHeight() const;
   unsigned int GetFrameTexture() const;

private:
   void Release();
   void AllocateStorage();

   GLuint _fbo = 0;
   GLuint _texture = 0;
   GLuint _rbo = 0;

   int _width = 0;
   int _height = 0;
};
