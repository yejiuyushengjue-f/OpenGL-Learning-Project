#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;

uniform vec3 objectColor;
uniform vec3 viewPos;

struct Material
{
	sampler2D diffuse;
	sampler2D specular;

	float shininess;
};

uniform Material material;

uniform float matrixlight;
uniform float matrixmove;

struct Light
{
	vec3 position;

	vec3 CameraPosition;
	vec3 CameraDirection;
	float cutOff;
	float outerCutOff;
	
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	float constant;
	float linear;
	float quadratic;
};

uniform Light light;

void main()
{
	float distance = length(light.position - FragPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

	// ambient 分量
	vec3 ambient = vec3(texture(material.diffuse, TexCoords)) * light.ambient;

	// diffuse 分量
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(light.position - FragPos);
	float diff = max(dot(norm, lightDir), 0.0f);
	vec3 diffuse = (vec3(texture(material.diffuse, TexCoords)) * diff) * light.diffuse;

	// specular 分量
	vec3 viewDir = normalize(viewPos - FragPos);
	vec3 halfwayDir = normalize(lightDir + viewDir);
	// Use surface normal for Blinn-Phong specular term
	float spec = pow(max(dot(norm, halfwayDir), 0.0f), material.shininess);
	vec3 specular = (vec3(texture(material.specular, TexCoords)) * spec) * light.specular;

	vec3 CameraLightDir = normalize(light.CameraPosition - FragPos);
	float theta = dot(CameraLightDir, normalize(-light.CameraDirection));
	float epsilon = light.cutOff - light.outerCutOff;
	float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0f, 1.0f);

	// diffuse 分量
	float CameDiff = max(dot(norm, CameraLightDir), 0.0f);
	vec3 CameDiffuse = (vec3(texture(material.diffuse, TexCoords)) * CameDiff) * light.diffuse * intensity;

	// specular 分量
	vec3 CameHalfwayDir = normalize(CameraLightDir + viewDir);
	float CameSpec = pow(max(dot(norm, CameHalfwayDir), 0.0f), material.shininess);
	vec3 CameSpecular =(vec3(texture(material.specular, TexCoords)) * CameSpec) * light.specular * intensity;

	vec3 result = (specular + diffuse + ambient) * attenuation + (CameDiffuse + CameSpecular);
	FragColor = vec4(result, 1.0f);
}