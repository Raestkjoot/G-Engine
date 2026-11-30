#include "Mesh.h"

Mesh::Mesh(const std::vector<float>& vertices, const std::vector<int>& attributes)
{
   int floatsPerVertex = 0;
   for (int components : attributes)
   {
      floatsPerVertex += components;
   }

   _vertexCount = (GLsizei)(vertices.size() / floatsPerVertex);

   glGenVertexArrays(1, &_vao);
   glBindVertexArray(_vao);

   glGenBuffers(1, &_vbo);
   glBindBuffer(GL_ARRAY_BUFFER, _vbo);
   glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
      vertices.data(), GL_STATIC_DRAW);

   GLsizei stride = floatsPerVertex * sizeof(float);
   size_t offset = 0;
   for (size_t i = 0; i < attributes.size(); ++i)
   {
      glVertexAttribPointer((GLuint)i, attributes[i], GL_FLOAT, GL_FALSE,
            stride, (void*)offset);
      glEnableVertexAttribArray((GLuint)i);
      offset += attributes[i] * sizeof(float);
   }

   glBindVertexArray(0);
}

Mesh::~Mesh()
{
   glDeleteBuffers(1, &_vbo);
   glDeleteVertexArrays(1, &_vao);
   _vao = 0;
   _vbo = 0;
   _vertexCount = 0;
}

Mesh::Mesh(Mesh&& other) noexcept : 
   _vao(other._vao), _vbo(other._vbo), _vertexCount(other._vertexCount)
{
   other._vao = 0;
   other._vbo = 0;
   other._vertexCount = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
   this->~Mesh();

   _vao = other._vao;
   other._vao = 0;

   _vbo = other._vbo;
   other._vbo = 0;

   _vertexCount = other._vertexCount;
   other._vertexCount = 0;

   return *this;
}

void Mesh::Draw() const
{
   glBindVertexArray(_vao);
   glDrawArrays(GL_TRIANGLES, 0, _vertexCount);
}
