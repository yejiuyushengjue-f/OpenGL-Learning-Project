#include "Model.h"
#include <iostream>

Model::~Model()
{
	// 释放所有在加载模型时分配的纹理
	for (Texture* tex : m_TexturesLoaded)
	{
		delete tex;
	}
	m_TexturesLoaded.clear();
}

void Model::Draw(Shader shader)
{
	for (Mesh& it : m_Meshs)
	{
		it.Draw(shader);
	}
}

void Model::LoadModel(std::string path)
{
	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

	// 检查场景和其根节点不为null，并且检查了它的一个标记(Flag)
	if ((!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode))
	{
		std::cout << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
		return;
	}
	// 记录模型文件目录，用于加载相对路径的纹理文件
	auto pos = path.find_last_of("/\\");
	if (pos != std::string::npos)
		directory = path.substr(0, pos);
	else
		directory = "";

	ProcessNode(scene->mRootNode, scene);
}
int cnt = 0;
void Model::ProcessNode(aiNode* node, const aiScene*& scene)
{
	// 处理节点的所有网格
	for (int i = 0; i < node->mNumMeshes; i++)
	{
		aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
		m_Meshs.push_back(ProcessMesh(mesh, scene));
	}
	// 递归处理其子节点
	for (int i = 0; i < node->mNumChildren; i++)
	{
		std::cout << cnt++ << std::endl;
		ProcessNode(node->mChildren[i], scene);
	}
}

Mesh Model::ProcessMesh(aiMesh* mesh, const aiScene*& scene)
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	std::vector<Texture*> textures;

	for (int i = 0; i < mesh->mNumVertices; i++)
	{
		Vertex vertex;
		glm::vec3 vector;

		// 处理位置
		vector.x = mesh->mVertices[i].x;
		vector.y = mesh->mVertices[i].y;
		vector.z = mesh->mVertices[i].z;
		vertex.Position = vector;

		// 处理法线
		if (mesh->mNormals)
		{
			vector.x = mesh->mNormals[i].x;
			vector.y = mesh->mNormals[i].y;
			vector.z = mesh->mNormals[i].z;
			vertex.Normal = vector;
		}
		else
		{
			vertex.Normal = glm::vec3(0.0f);
		}

		// 处理纹理坐标
		if (mesh->mTextureCoords[0]) // 网格是否有纹理坐标？
		{
			glm::vec2 vec;
			vec.x = mesh->mTextureCoords[0][i].x;
			vec.y = mesh->mTextureCoords[0][i].y;
			vertex.TexCoords = vec;
		}
		else
			vertex.TexCoords = glm::vec2(0.0f, 0.0f);

		vertices.push_back(vertex);
	}

	// 由 assimp 中的面元处理索引
	for (int i = 0; i < mesh->mNumFaces; i++)
	{
		aiFace face = mesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
			indices.push_back(face.mIndices[j]);
	}

	// 处理材质
	if (mesh->mMaterialIndex >= 0)
	{
		aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
		std::vector<Texture*> diffuseMaps = LoadMaterialTextures(material, aiTextureType_DIFFUSE, "material.diffuse", scene);
		textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());

		std::vector<Texture*> specularMaps = LoadMaterialTextures(material, aiTextureType_SPECULAR, "material.specular", scene);
		textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());

		// 根据需要还可以加载法线贴图、位移贴图等：
		// std::vector<Texture*> normalMaps = LoadMaterialTextures(material, aiTextureType_HEIGHT, "texture_normal");
		// textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());
	}

	// 构造并返回 Mesh（注意 Mesh 接受 Texture* 列表）
	return Mesh(vertices, indices, textures);
}

std::vector<Texture*> Model::LoadMaterialTextures(aiMaterial* mat,
	aiTextureType type, const std::string& typeName, const aiScene* scene)
{
	std::vector<Texture*> textures;
	if (!mat) return textures;

	unsigned int count = mat->GetTextureCount(type);
	for (unsigned int i = 0; i < count; i++)
	{
		aiString str;
		mat->GetTexture(type, i, &str);

		// 检查是否已经加载过这个纹理
		std::string filename = std::string(str.C_Str());

		// handle embedded textures
		if (!filename.empty() && filename[0] == '*') {
			// format is "*<index>"
			int texIndex = atoi(filename.c_str()+1);
			if (scene->mTextures && texIndex >=0 && texIndex < (int)scene->mNumTextures) {
				aiTexture* atex = scene->mTextures[texIndex];
				// attempt to load from compressed format in memory
				if (atex->mHeight == 0 && atex->pcData) {
					int w=0,h=0,channels=0; // stb can load from memory
					int size = (int)atex->mWidth;
					unsigned char* data = stbi_load_from_memory((stbi_uc*)atex->pcData, size, &w, &h, &channels, 0);
					if (data) {
						// create OpenGL texture directly
						Texture* tex = new Texture("", typeName, GL_TEXTURE_2D);
						// We can't reuse existing constructor easily; as a fallback, skip embedding handling for now
						stbi_image_free(data);
						// Not adding to textures; better to implement full embedded support later
					}
				}
				continue; // skip further file-based loading
			}
		}

		// compute full path for relative filenames
		std::string fullpath = filename;
		if (!directory.empty()) {
			// only join when relative
			if (!(filename.size() > 0 && (filename[0] == '/' || filename[0] == '\\' || (filename.size() > 1 && filename[1]==':')))) {
				fullpath = directory + "/" + filename;
			}
		}

		// 检查是否已经加载过这个纹理
		bool alreadyLoaded = false;
		for (Texture* loadedTex : m_TexturesLoaded)
		{
			if (loadedTex && loadedTex->GetPath() == fullpath)
			{
				textures.push_back(loadedTex);
				alreadyLoaded = true;
				break;
			}
		}
		if (alreadyLoaded) continue;

		// 创建Texture对象
		Texture* tex = new Texture(fullpath.c_str(), typeName, GL_TEXTURE_2D);
		if (tex->GetID() != 0)
		{
			textures.push_back(tex);
			m_TexturesLoaded.push_back(tex);
		}
		else
		{
			std::cout << "Failed to load texture: " << fullpath << std::endl;
			delete tex;
		}
	}

	return textures;
}
