#include "Shader.h"

Shader::Shader(const char* vertexShaderPath, const char* fragmentShaderPath)
{
	// 1. 读取文件并创建/编译着色器
	std::string vertexCode;
	std::string fragmentCode;
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;

	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	try
	{
		vShaderFile.open(vertexShaderPath);
		fShaderFile.open(fragmentShaderPath);
		std::stringstream vShaderStream, fShaderStream;

		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();

		vShaderFile.close();
		fShaderFile.close();

		vertexCode	 = vShaderStream.str();
		fragmentCode = fShaderStream.str();
	}
	catch (std::ifstream::failure e)
	{
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
	}

	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();

	// 2. 创建着色器
	unsigned int vertexShader, fragmentShader;
	int success;
	char infoLog[512];

	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vShaderCode, NULL);
	glCompileShader(vertexShader);

	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fShaderCode, NULL);
	glCompileShader(fragmentShader);

	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	m_ID = glCreateProgram();
	glAttachShader(m_ID, vertexShader);
	glAttachShader(m_ID, fragmentShader);
	glLinkProgram(m_ID);

	glGetProgramiv(m_ID, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(m_ID, 512, nullptr, infoLog);
		std::cout << "ERROR::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
	}
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void Shader::use() const
{
	glUseProgram(m_ID);
}

void Shader::SetInt(const std::string& name, int val) const
{
	int loc = FindUniformLocation(name);
	if (loc == -1) {
		std::cout << "Warning: uniform '" << name << "' not found in shader " << m_ID << std::endl;
	}
	glUniform1i(loc, val);
}

void Shader::SetBool(const std::string& name, bool val) const
{
	glUniform1i(FindUniformLocation(name), (int)val);
}

void Shader::SetFloat(const std::string& name, float val) const
{
	glUniform1f(FindUniformLocation(name), val);
}

void Shader::SetUniform4f(const std::string& name, const glm::vec4& vec) const
{
	glUniform4f(FindUniformLocation(name), vec.x, vec.y, vec.z, vec.w);
}

void Shader::SetUniformMatrix4fv(const std::string& name, int count, bool ifTranspose, const glm::mat4& matrix) const
{
	if (ifTranspose)
		glUniformMatrix4fv(FindUniformLocation(name), count, GL_TRUE, glm::value_ptr(matrix));
	else
		glUniformMatrix4fv(FindUniformLocation(name), count, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::SetUniformMatrix3fv(const std::string& name, int count, bool ifTranspose, const glm::mat3& matrix) const
{
	if (ifTranspose)
		glUniformMatrix3fv(FindUniformLocation(name), count, GL_TRUE, glm::value_ptr(matrix));
	else
		glUniformMatrix3fv(FindUniformLocation(name), count, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::SetVec3f(const std::string& name, const glm::vec3& vec)
{
	glUniform3f(FindUniformLocation(name), vec.x, vec.y, vec.z);
}