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
	sampler2D emission;
	float shininess;
};

uniform Material material;

uniform float matrixlight;
uniform float matrixmove;

struct Light
{
	vec3 position;
	
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

uniform Light light;

void main()
{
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
	
	// emission 分量
	vec3 emission = matrixlight * texture(material.emission, vec2(TexCoords.x, TexCoords.y + matrixmove)).rgb;

	vec3 result = specular + diffuse + ambient + emission;
	FragColor = vec4(result, 1.0f);
}