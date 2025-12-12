#pragma once
#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>

#include <vector>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"
#include "Texture.h"

struct Vertex
{
	glm::vec3 Position;
	glm::vec3 Normal;
	glm::vec2 TexCoords;
};

class Mesh
{
public:
	Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture*> textures);
	// Draw the mesh. Textures are expected to have been bound to units via Texture::BindToUnit beforehand.
	void Draw(const Shader& shader) const;
private:
	std::vector<Vertex> m_Verties;
	std::vector<unsigned int> m_Indices;
	std::vector<Texture*> m_Textures; // pointers to Texture objects managed elsewhere

	unsigned int VAO, VBO, EBO;
	
	void SetUpMesh();
};

#endif // !MESH_H