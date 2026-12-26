#include "Framebuffer.h"

#include <utility>
#include <iostream>

Framebuffer::Framebuffer(int width, int height)
   : _width(width), _height(height)
{
   glGenFramebuffers(1, &_fbo);
   glGenTextures(1, &_texture);
   glGenRenderbuffers(1, &_rbo);

   AllocateStorage();

   glBindFramebuffer(GL_FRAMEBUFFER, _fbo);
   glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _texture, 0);
   glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, _rbo);

   if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
   {
      std::cerr << "Framebuffer is not complete\n";
   }

   Unbind();
}

Framebuffer::~Framebuffer()
{
   Release();
}

Framebuffer::Framebuffer(Framebuffer&& other) noexcept
   : _fbo(std::exchange(other._fbo, 0)),
     _texture(std::exchange(other._texture, 0)),
     _rbo(std::exchange(other._rbo, 0)),
     _width(std::exchange(other._width, 0)),
     _height(std::exchange(other._height, 0))
{
}

Framebuffer& Framebuffer::operator=(Framebuffer&& other) noexcept
{
   if (this != &other)
   {
      Release();
      _fbo = std::exchange(other._fbo, 0);
      _texture = std::exchange(other._texture, 0);
      _rbo = std::exchange(other._rbo, 0);
      _width = std::exchange(other._width, 0);
      _height = std::exchange(other._height, 0);
   }

   return *this;
}

void Framebuffer::Bind() const
{
   glBindFramebuffer(GL_FRAMEBUFFER, _fbo);
   glViewport(0, 0, _width, _height);
}

void Framebuffer::Unbind()
{
   glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Framebuffer::Resize(int width, int height)
{
   if (width <= 0 || height <= 0) return;
   if (width == _width && height == _height) return;

   _width = width;
   _height = height;
   AllocateStorage();
}

int Framebuffer::GetWidth() const
{
   return _width;
}

int Framebuffer::GetHeight() const
{
   return _height;
}

unsigned int Framebuffer::GetFrameTexture() const
{
   return (unsigned int)_texture;
}

void Framebuffer::Release()
{
   glDeleteFramebuffers(1, &_fbo);
   glDeleteTextures(1, &_texture);
   glDeleteRenderbuffers(1, &_rbo);
   _fbo = _texture = _rbo = 0;
   _width = _height = 0;
}

void Framebuffer::AllocateStorage()
{
   glBindTexture(GL_TEXTURE_2D, _texture);
   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, _width, _height, 0,
                GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
   glBindTexture(GL_TEXTURE_2D, 0);

   glBindRenderbuffer(GL_RENDERBUFFER, _rbo);
   glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, _width, _height);
   glBindRenderbuffer(GL_RENDERBUFFER, 0);
}
