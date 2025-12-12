#ifndef TEXTURE_H
#define TEXTURE_H
#include "stb_image.h"
#include <glad/glad.h>
#include "Shader.h"

#include <string>
#include <iostream>

class Texture
{
public:
    // 支持可选 sRGB 内部格式（默认关闭）
    Texture(const char* texturePath, const std::string& name, GLenum target, bool srgb = false);
    ~Texture();
    Texture(const Texture&) = delete;               // 禁止拷贝
    Texture& operator=(const Texture&) = delete;

    void SetTexture(GLenum dir, GLenum solution, float* borderColor = nullptr);     // 设置纹理的各种属性
    void BindToUnit(const Shader& program, unsigned int pos);                       // 绑定纹理在 OpenGL 中的位置    // 该绑定要求 shader program 已被启用
    void Use();     // 激活使用纹理
    const unsigned int GetID() const { return m_ID; }
    const std::string& GetName() const { return m_Name; }
    const std::string& GetPath() const { return m_Path; }

private:
    unsigned int m_ID, m_Unit;
    std::string m_Name;
    std::string m_Path;
    GLenum m_Target;
    bool m_Srgb;
    int m_Width;
    int m_Height;
    int m_Channels;
};

#endif