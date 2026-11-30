#pragma once

#include <glad/gl.h>
#include <cstddef>
#include <vector>

class Mesh
{
public:
   Mesh(const std::vector<float>& vertices, const std::vector<int>& attributes);
   ~Mesh();

   Mesh(const Mesh&) = delete;
   Mesh& operator=(const Mesh&) = delete;

   Mesh(Mesh&& other) noexcept;
   Mesh& operator=(Mesh&& other) noexcept;

   void Draw() const;

private:
   GLuint _vao = 0;
   GLuint _vbo = 0;
   GLuint _vertexCount = 0;
};
