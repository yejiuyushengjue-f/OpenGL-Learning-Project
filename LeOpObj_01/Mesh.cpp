#include "Mesh.h"


Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture*> textures)
{
	m_Verties = vertices;
	m_Indices = indices;
	m_Textures = textures;

	SetUpMesh();
}

void Mesh::Draw(const Shader& shader) const
{
    // 为每个纹理绑定到纹理单元并设置uniform
    unsigned int diffuseNr = 0;
    unsigned int specularNr = 0;

    for (size_t i = 0; i < m_Textures.size(); i++)
    {
        if (!m_Textures[i] || m_Textures[i]->GetID() == 0) continue;

        // 激活纹理单元
        glActiveTexture(GL_TEXTURE0 + i);

        // 获取纹理类型以设置正确的uniform名称
        std::string name = m_Textures[i]->GetName(); // 需要Texture类添加GetName()
        if (name == "material.diffuse")
        {
            name = "material.diffuse";
        }
        else if (name == "material.specular")
        {
            name = "material.specular";
        }

        // 设置uniform并绑定纹理
        shader.SetInt(name.c_str(), i);
        glBindTexture(GL_TEXTURE_2D, m_Textures[i]->GetID());
    }

    // draw mesh
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_Indices.size()),
        GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    // 重置纹理单元
    glActiveTexture(GL_TEXTURE0);
}

void Mesh::SetUpMesh()
{
	//生成 VAO、VBO、EBO
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	//绑定当前 VAO以设置其信息
	glBindVertexArray(VAO);
	
	//绑定 VBO 并填充数据
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, m_Verties.size() * sizeof(Vertex), &m_Verties[0], GL_STATIC_DRAW);

	//绑定 EBO 并填充数据
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_Indices.size() * sizeof(unsigned int), &m_Indices[0], GL_STATIC_DRAW);

	// 向 OpenGL 指明 VBO 数据解释
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), 0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));

	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

	//解绑当前 VAO
	glBindVertexArray(0);
}
