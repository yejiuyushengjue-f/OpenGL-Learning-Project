#pragma once
#ifndef MODEL_H
#define MODEL_H

#include <vector>
#include <string>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"
#include "Shader.h"

class Model
{
public:
	Model(const char* path)
	{
		LoadModel(path);
	}
	~Model();
	void Draw(Shader shader);
private:
	// 模型数据
	std::vector<Mesh> m_Meshs;
	std::vector<Texture*> m_TexturesLoaded; // 记录加载的纹理
	std::string directory;

	void LoadModel(std::string path);
	void ProcessNode(aiNode* node, const aiScene*& scene);
	Mesh ProcessMesh(aiMesh* mesh, const aiScene*& scene);
	std::vector<Texture*> LoadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName, const aiScene* scene);
};

#endif // !MODEL_H