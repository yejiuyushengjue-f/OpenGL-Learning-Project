#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;
in vec4 View;
uniform sampler2D spotlightMap;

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

struct DirLight
{
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};
uniform DirLight dirlight;

vec3 CalcDirLight(DirLight light, vec3 norm, vec3 viewDir)
{
	vec3 lightDir = normalize(light.direction);

	// diffuse 分量
	float diff = max(dot(norm, lightDir), 0.0f);
	// specular 分量
	vec3 halfwayDir = normalize(lightDir + viewDir);
	float spec = pow(max(dot(norm, halfwayDir), 0.0f), material.shininess);

	vec3 ambient = vec3(texture(material.diffuse, TexCoords)) * light.ambient;
	vec3 diffuse = (vec3(texture(material.diffuse, TexCoords)) * diff) * light.diffuse;
	vec3 specular = (vec3(texture(material.specular, TexCoords)) * spec) * light.specular;

	return (ambient + diffuse + specular);
}

struct PointLight
{
	vec3 position;

	float constant;
	float linear;
	float quadratic;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};
#define N_POINT_LIGHTS 4
uniform PointLight pointlight[N_POINT_LIGHTS];

vec3 CalcPointLight(PointLight light, vec3 norm, vec3 fragPos, vec3 viewDir)
{
	vec3 lightDir = normalize(light.position - fragPos);
	
	// diffuse 分量
	float diff = max(dot(norm, lightDir), 0.0f);
	// specular 分量
	vec3 halfwayDir = normalize(lightDir + viewDir);
	float spec = pow(max(dot(norm, halfwayDir), 0.0f), material.shininess);

	float distance = length(light.position - fragPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

	vec3 ambient = vec3(texture(material.diffuse, TexCoords)) * light.ambient * attenuation;
	vec3 diffuse = (vec3(texture(material.diffuse, TexCoords)) * diff) * light.diffuse * attenuation;
	vec3 specular = (vec3(texture(material.specular, TexCoords)) * spec) * light.specular * attenuation;

	return (ambient + diffuse + specular);
}

struct SpotLight
{
	vec3 position;
	vec3 direction;
	float innerCutOff;
	float outerCutOff;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};
uniform SpotLight spotlight;

vec3 CalcSpotLight(SpotLight light, vec3 norm, vec3 fragPos, vec3 viewDir)
{
	vec3 lightDir = normalize(light.position - fragPos);
	float theta = dot(lightDir, normalize(-light.direction));
	float epsilon = light.innerCutOff - light.outerCutOff;
	float intensity = 0.0;
	if(theta > light.outerCutOff) {
	    intensity = clamp((theta - light.outerCutOff) / (light.innerCutOff - light.outerCutOff), 0.0, 1.0);
	}

	// diffuse 分量
	float diff = max(dot(norm, lightDir), 0.0f);
	// specular 分量
	vec3 halfwayDir = normalize(lightDir + viewDir);
	float spec = pow(max(dot(norm, halfwayDir), 0.0f), material.shininess);

	vec3 ambient = vec3(texture(material.diffuse, TexCoords)) * light.ambient; // ambient usually not scaled by intensity
	vec3 diffuse = (vec3(texture(material.diffuse, TexCoords)) * diff) * light.diffuse * intensity;
	vec3 specular = (vec3(texture(material.specular, TexCoords)) * spec) * light.specular * intensity;

	vec2 texcoord = normalize(View.xyz).xy;
	vec3 spotdiffuse = texture(spotlightMap, (texcoord.xy ) / 0.5 + 0.5).rgb * diff * intensity;

	return (ambient + diffuse + specular + spotdiffuse);
}

void main()
{
	float depth = LinearizeDepth(gl_FragCoord.z) / far;
	FragColor = vec4(vec3(depth), 1.0);

	vec3 result = CalcDirLight(dirlight, norm, viewDir);
	
	for (int i = 0; i < N_POINT_LIGHTS; i++)
		result += CalcPointLight(pointlight[i], norm, FragPos, viewDir);

	result += CalcSpotLight(spotlight, norm, FragPos, viewDir);

	FragColor = vec4(result, 1.0f);
}