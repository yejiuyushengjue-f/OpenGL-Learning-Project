#include "Texture.h"

static void CheckGLError(const char* when)
{
	GLenum err = glGetError();
	if (err != GL_NO_ERROR)
	{
		std::cout << "OpenGL error after " << when << ":0x" << std::hex << err << std::dec << std::endl;
	}
}

Texture::Texture(const char* texturePath, const std::string& name, GLenum target, bool srgb)
	:m_ID(0), m_Unit(0), m_Name(name), m_Target(target), m_Srgb(srgb), m_Width(0), m_Height(0), m_Channels(0), m_Path(texturePath)
{
	stbi_set_flip_vertically_on_load(true);	// 设置读取图片时上下颠倒

	unsigned char* data = stbi_load(texturePath, &m_Width, &m_Height, &m_Channels,0);
	if (!data)
	{
		std::cout << "Failed to load texture: " << texturePath << "\nstb_image error: " << stbi_failure_reason() << std::endl;
		return;
	}

	std::cout << "Loaded texture '" << texturePath << "' (" << m_Width << "x" << m_Height << ", ch=" << m_Channels << ")" << std::endl;

	// 调整像素对齐，处理非常规宽度
	GLint prevAlignment =0;
	glGetIntegerv(GL_UNPACK_ALIGNMENT, &prevAlignment);
	//计算合适的对齐（最大为8）
	int rowBytes = m_Width * std::max(1, m_Channels);
	if (rowBytes %8 ==0) glPixelStorei(GL_UNPACK_ALIGNMENT,8);
	else if (rowBytes %4 ==0) glPixelStorei(GL_UNPACK_ALIGNMENT,4);
	else if (rowBytes %2 ==0) glPixelStorei(GL_UNPACK_ALIGNMENT,2);
	else glPixelStorei(GL_UNPACK_ALIGNMENT,1);

	glGenTextures(1, &m_ID);
	glBindTexture(m_Target, m_ID);

	//选择合适的内部格式与像素格式
	GLenum internalFormat = GL_RGB8;
	GLenum dataFormat = GL_RGB;

	// 自动选择合适的像素格式
	if (m_Channels ==1)
	{
		internalFormat = GL_R8;
		dataFormat = GL_RED;
	}
	else if (m_Channels ==3)
	{
		internalFormat = m_Srgb ? GL_SRGB8 : GL_RGB8;
		dataFormat = GL_RGB;
	}
	else if (m_Channels ==4)
	{
		internalFormat = m_Srgb ? GL_SRGB8_ALPHA8 : GL_RGBA8;
		dataFormat = GL_RGBA;
	}

	// 上传纹理数据（使用 m_Target 支持其他类型）
	if (m_Target == GL_TEXTURE_2D || m_Target == GL_TEXTURE_CUBE_MAP)
	{
		// 针对立方图像，用户需按面上传不同图片；这里仅作为2D 或单面 CubeMap 的通用上传
		glTexImage2D(m_Target,0, internalFormat, m_Width, m_Height,0, dataFormat, GL_UNSIGNED_BYTE, data);
	}
	else
	{
		// 对于其它 target，仍尝试2D 上传方式（可扩展）
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, m_Width, m_Height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
	}

	// 单通道纹理设置 swizzle，以便在 shader 中作为 RGB 使用
	if (m_Channels ==1)
	{
		GLint swizzleMask[] = {GL_RED, GL_RED, GL_RED, GL_ONE};
		glTexParameteriv(m_Target, GL_TEXTURE_SWIZZLE_RGBA, swizzleMask);
	}

	glGenerateMipmap(m_Target);

	// 默认过滤和环绕，可通过 SetTexture 修改
	glTexParameteri(m_Target, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(m_Target, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(m_Target, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(m_Target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	CheckGLError("Texture upload");

	// 恢复像素对齐
	glPixelStorei(GL_UNPACK_ALIGNMENT, prevAlignment);

	stbi_image_free(data);
}

Texture::~Texture()
{
	if (m_ID)
		glDeleteTextures(1, &m_ID);
}

void Texture::SetTexture(GLenum dir, GLenum solution, float* borderColor)
{
	// 确保纹理被绑定以设置参数
	GLint prev =0;
	if (m_Target == GL_TEXTURE_2D)
		glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev);
	else if (m_Target == GL_TEXTURE_CUBE_MAP)
		glGetIntegerv(GL_TEXTURE_BINDING_CUBE_MAP, &prev);

	glBindTexture(m_Target, m_ID);

	if (solution == GL_CLAMP_TO_BORDER)
	{
		glTexParameteri(m_Target, dir, solution);
		if (borderColor)
			glTexParameterfv(m_Target, GL_TEXTURE_BORDER_COLOR, borderColor);
	}
	else
	{
		glTexParameteri(m_Target, dir, solution);
	}

	// 恢复之前绑定
	glBindTexture(m_Target, prev);

	CheckGLError("SetTexture");
}

void Texture::BindToUnit(const Shader& program, unsigned int pos)
{
	m_Unit = pos;
	// 要求外部在调用时启用 shader，如果没有可选择启用：
	// const_cast<Shader&>(program).use();
	// Ensure the intended program is active before setting its sampler uniform
	const_cast<Shader&>(program).use();
	program.SetInt(m_Name, (int)pos);
	std::cout << "Bound texture '" << m_Path << "' to unit " << m_Unit << " for program " << program.GetShaderProgramID() << std::endl;
}

void Texture::Use()
{
	glActiveTexture(GL_TEXTURE0 + m_Unit);
	glBindTexture(m_Target, m_ID);
}
