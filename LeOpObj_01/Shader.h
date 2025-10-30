#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader
{
public:
	Shader(const char* vertexShaderPath, const char* fragmentShaderPath);

	// 激活函数
	void use() const;
	// Uniform 工具函数
	void SetInt(const std::string& name, int val) const;
	void SetBool(const std::string& name, bool val) const;
	void SetFloat(const std::string& name, float val) const;
	void SetUniform4f(const std::string& name, float val1, float val2, float val3, float val4) const;

	//其他函数：
	int GetShaderProgramID() const
	{
		return m_ID;
	}
private:
	unsigned int m_ID;	// Shader Program 的 ID

	int FindUniformLocation(const std::string& name) const
	{
		return glGetUniformLocation(m_ID, name.c_str());
	}
};

#endif