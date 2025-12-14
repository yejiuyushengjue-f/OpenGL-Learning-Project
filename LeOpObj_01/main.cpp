#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

#include "Shader.h"
#include "Texture.h"
#include "Camera.h"
#include "Model.h"


const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 1200;

const float PI = 3.1415926;

float mixValue = 0.2;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);	// 摄像头的方向向量
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

Camera camera(cameraPos, cameraFront, cameraUp);

void frame_buffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);		// glViewport函数前两个参数控制窗口左下角的位置。第三个和第四个参数控制渲染窗口的宽度和高度（像素）
}

void mouse_callback(GLFWwindow* window, double xPos, double yPos)
{
	camera.MoveMouse(xPos, yPos);
}

void scroll_callback(GLFWwindow* window, double xOffset, double yOffset)
{
	camera.Scroll(yOffset);
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)	// 如果没有按下，glfwGetKey将会返回GLFW_RELEASE
		glfwSetWindowShouldClose(window, true);

	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
	{
		mixValue += 0.001f;
		if (mixValue > 1.0f)
			mixValue = 1.0f;
	}

	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
	{
		mixValue -= 0.001f;
		if (mixValue < 0.0f)
			mixValue = 0.0f;
	}

	// Camera movement mapped to Camera::MoveDirection
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.Move(Camera::MoveDirection::Forward, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.Move(Camera::MoveDirection::Backward, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.Move(Camera::MoveDirection::Left, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.Move(Camera::MoveDirection::Right, deltaTime);
	// Move vertically while Space (up) or Left Control (down) is held
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
		camera.Move(Camera::MoveDirection::Up, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
		camera.Move(Camera::MoveDirection::Down, deltaTime);
}

int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", nullptr, nullptr);
	if (window == nullptr)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	glfwSetFramebufferSizeCallback(window, frame_buffer_size_callback);

	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);	// 设置鼠标输入，隐藏光标，并捕捉(Capture)它

	glfwSetCursorPosCallback(window, mouse_callback);				// 注册鼠标位置移动回调函数

	glfwSetScrollCallback(window, scroll_callback);					// 注册缩放回调函数

	// GLAD是用来管理OpenGL的函数指针的，所以在调用任何OpenGL的函数之前我们需要初始化GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))		// 给GLAD传入了用来加载系统相关的OpenGL函数指针地址的函数
	{																// GLFW给我们的是glfwGetProcAddress，它根据我们编译的系统定义了正确的函数
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// 使用所封装的 Shader 类创建一个 Shader program
	Shader program("Shader/vertex.shader", "Shader/fragment.shader");

	Model ourModel("res/objects/backpack/backpack.obj");

	// 使用顶点缓冲对象（VBO）向OpenGL中传入顶点数据
	float vertices[] = {
		// 位置坐标 (x, y, z)
		// 前面 (Z = -0.5)
		-0.5f, -0.5f, -0.5f,	 0.0f, 0.0f, -1.0f,		 0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f,	 0.0f, 0.0f, -1.0f,		 1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,	 0.0f, 0.0f, -1.0f,		 1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,	 0.0f, 0.0f, -1.0f,		 0.0f, 1.0f,

		// 后面 (Z = 0.5)
		-0.5f, -0.5f,  0.5f,	 0.0f, 0.0f, 1.0f,		 0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,	 0.0f, 0.0f, 1.0f,		 1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,	 0.0f, 0.0f, 1.0f,		 1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,	 0.0f, 0.0f, 1.0f,		 0.0f, 1.0f,

		// 左面 (X = -0.5)
		-0.5f, -0.5f, -0.5f,	 -1.0f, 0.0f, 0.0f,		 0.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,	 -1.0f, 0.0f, 0.0f,		 1.0f, 0.0f,
		-0.5f,  0.5f,  0.5f,	 -1.0f, 0.0f, 0.0f,		 1.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,	 -1.0f, 0.0f, 0.0f,		 0.0f, 1.0f,

		// 右面 (X = 0.5)
		 0.5f, -0.5f, -0.5f,	 1.0f, 0.0f, 0.0f,		 0.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,	 1.0f, 0.0f, 0.0f,		 1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,	 1.0f, 0.0f, 0.0f,		 1.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,	 1.0f, 0.0f, 0.0f,		 0.0f, 1.0f,

		 // 底面 (Y = -0.5)
		 -0.5f, -0.5f, -0.5f,	 0.0f, -1.0f, 0.0f,		 0.0f, 0.0f,
		  0.5f, -0.5f, -0.5f,	 0.0f, -1.0f, 0.0f,		 1.0f, 0.0f,
		  0.5f, -0.5f,  0.5f,	 0.0f, -1.0f, 0.0f,		 1.0f, 1.0f,
		 -0.5f, -0.5f,  0.5f,	 0.0f, -1.0f, 0.0f,		 0.0f, 1.0f,

		 // 顶面 (Y = 0.5)
		 -0.5f,  0.5f, -0.5f,	 0.0f, 1.0f, 0.0f,		 0.0f, 0.0f,
		  0.5f,  0.5f, -0.5f,	 0.0f, 1.0f, 0.0f,		 1.0f, 0.0f,
		  0.5f,  0.5f,  0.5f,	 0.0f, 1.0f, 0.0f,		 1.0f, 1.0f,
		 -0.5f,  0.5f,  0.5f,	 0.0f, 1.0f, 0.0f,		 0.0f, 1.0f
	};

	unsigned int indices[] = {
		// 前面
		0, 1, 2,
		2, 3, 0,

		// 后面  
		4, 5, 6,
		6, 7, 4,

		// 左面
		8, 9, 10,
		10, 11, 8,

		// 右面
		12, 13, 14,
		14, 15, 12,

		// 底面
		16, 17, 18,
		18, 19, 16,

		// 顶面
		20, 21, 22,
		22, 23, 20
	};

	// 绑定顶点数组对象（VAO）
	unsigned int VAO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);	// 绑定VAO

	unsigned int VBO;	// 顶点缓冲对象
	glGenBuffers(1, &VBO);	// 生成一个带有缓冲ID的VBO对象

	unsigned int EBO;	// 元素缓冲对象 / 索引缓冲对象
	glGenBuffers(1, &EBO);

	// 把顶点数组复制到缓冲中供OpenGL使用
	glBindBuffer(GL_ARRAY_BUFFER, VBO);	// 把新创建的缓冲绑定到GL_ARRAY_BUFFER目标上
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);	// 一个专门用来把用户定义的数据复制到当前绑定缓冲的函数

	// 复制我们的索引数组到一个索引缓冲中，供OpenGL使用
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// 告诉OpenGL该如何解析顶点数据（应用到逐个顶点属性上）
	// 顶点属性
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);	// 以顶点属性位置值作为参数，启用顶点属性

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	program.use();
	program.SetVec3f("objectColor", glm::vec3(1.0f, 0.5f, 0.31f));

	Texture diffuseMap("res/container2.png", "material.diffuse", GL_TEXTURE_2D);
	if (diffuseMap.GetID() == 0) {
		std::cout << "Failed to load diffuse map!" << std::endl;
	}
	diffuseMap.BindToUnit(program, 0);

	Texture specularMap("res/container2_specular.png", "material.specular", GL_TEXTURE_2D);
	if (specularMap.GetID() == 0) {
		std::cout << "Failed to load specular map!" << std::endl;
	}
	specularMap.BindToUnit(program, 1);  // 使用纹理单元1

	Texture spotlightMap("res/cc.jpg", "spotlightMap", GL_TEXTURE_2D);
	if (spotlightMap.GetID() == 0) {
		std::cout << "Failed to load specular map!" << std::endl;
	}
	spotlightMap.BindToUnit(program, 2);

	
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	glm::mat4 view = glm::mat4(1.0f);
	glm::mat4 projection = glm::mat4(1.0f);

	// 启用深度测试
	glEnable(GL_DEPTH_TEST);

	// 启用模板测试
	glEnable(GL_STENCIL_TEST);

	// 光源的加载
	Shader lightprogram("Shader/vertex.shader", "Shader/lightfragment.shader");

	unsigned int lightVAO;
	glGenVertexArrays(1, &lightVAO);
	glBindVertexArray(lightVAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	// Bind the element buffer to the light VAO so glDrawElements can be used
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

	// 顶点属性
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);	// 以顶点属性位置值作为参数，启用顶点属性

	glm::vec3 pointLightPositions[] = {
		glm::vec3(0.7f,  0.2f,  2.0f),
		glm::vec3(2.3f, -3.3f, -4.0f),
		glm::vec3(-4.0f,  2.0f, -12.0f),
		glm::vec3(0.0f,  0.0f, -3.0f)
	};

	glm::mat4 model2 = glm::mat4(1.0f);

	Shader singleprogram("Shader/vertex.shader", "Shader/singlefragment.shader");

	Model singleModel("res/objects/backpack/backpack.obj");

	while (!glfwWindowShouldClose(window))	// glfwWindowShouldClose函数在我们每次循环的开始前检查一次GLFW是否被要求退出，如果是的话，该函数返回true，渲染循环将停止运行
	{
		processInput(window);

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);	// glClearColor函数是一个状态设置函数，设置清空屏幕所用的颜色

		glEnable(GL_DEPTH_TEST);
		glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

		// 清除深度缓存中的深度值
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);			// glClear函数则是一个状态使用的函数，清除颜色缓冲之后，整个颜色缓冲都会被填充为glClearColor里所设置的颜色
		
		// 确保在绘制正方体时不会更新模板缓冲，从而不会绘制正方体的边缘
		glStencilMask(0x00);

		float timeValue = glfwGetTime();

		deltaTime = timeValue - lastFrame;
		lastFrame = timeValue;

		// 更新点光源位置
		for (int i = 0; i < 4; i++) {
			pointLightPositions[i].x = 1.0f + sin(timeValue) * 2.0f;
			pointLightPositions[i].y = sin(timeValue / 2.0f) * 1.0f;
		}

		glm::vec3 lightColor = glm::vec3(1.0f);
		lightColor.x = abs(sin(timeValue * 2.0f));
		lightColor.y = abs(sin(timeValue * 0.7f));
		lightColor.z = abs(sin(timeValue * 1.3f));

		// --- Use object shader and upload lightPos after updating it ---
		program.use();

		program.SetUniformMatrix4fv("model", 1, false, model);

		view = camera.GetViewMatrix();
		program.SetUniformMatrix4fv("view", 1, false, view);

		projection = glm::perspective(glm::radians(camera.GetFov()), (float)SCR_WIDTH / SCR_HEIGHT, 0.1f, 100.0f);
		program.SetUniformMatrix4fv("projection", 1, false, projection);

		// 设置材质
		program.SetFloat("material.shininess", 32.0f);

		// 设置定向光
		program.SetVec3f("dirlight.direction", glm::vec3(-0.2f, -1.0f, -0.3f));
		program.SetVec3f("dirlight.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
		program.SetVec3f("dirlight.diffuse", glm::vec3(0.5f, 0.5f, 0.5f));
		program.SetVec3f("dirlight.specular", glm::vec3(1.0f, 1.0f, 1.0f));

		// 设置点光源
		for (int i = 0; i < 4; i++) {
			std::string index = "pointlight[" + std::to_string(i) + "]";
			program.SetVec3f((index + ".position").c_str(), pointLightPositions[i]);
			program.SetFloat((index + ".constant").c_str(), 1.0f);
			program.SetFloat((index + ".linear").c_str(), 0.09f);
			program.SetFloat((index + ".quadratic").c_str(), 0.032f);
			program.SetVec3f((index + ".ambient").c_str(), glm::vec3(0.2f, 0.2f, 0.2f));
			program.SetVec3f((index + ".diffuse").c_str(), glm::vec3(0.5f, 0.5f, 0.5f));
			program.SetVec3f((index + ".specular").c_str(), glm::vec3(1.0f, 1.0f, 1.0f));
		}

		// 设置聚光灯
		program.SetVec3f("spotlight.position", camera.GetPosition());
		program.SetVec3f("spotlight.direction", camera.GetFront());
		program.SetFloat("spotlight.innerCutOff", glm::cos(glm::radians(12.5f)));
		program.SetFloat("spotlight.outerCutOff", glm::cos(glm::radians(17.5f)));
		program.SetVec3f("spotlight.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
		program.SetVec3f("spotlight.diffuse", glm::vec3(0.5f, 0.5f, 0.5f));
		program.SetVec3f("spotlight.specular", glm::vec3(1.0f, 1.0f, 1.0f));

		program.SetVec3f("viewPos", camera.GetPosition());

		diffuseMap.Use();
		specularMap.Use();
		spotlightMap.Use();
		
		glBindVertexArray(VAO);
		// Draw a single cube (removed original 10-box loop)
		{
			glm::mat4 cubeModel = glm::mat4(1.0f);
			cubeModel = glm::translate(cubeModel, glm::vec3(0.0f, 0.0f, 0.0f));
			float angle = timeValue * 20.0f;
			cubeModel = glm::rotate(cubeModel, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
			program.SetUniformMatrix4fv("model", 1, false, cubeModel);

			// 在 CPU 端实现法线矩阵的计算
			glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(cubeModel)));
			program.SetUniformMatrix3fv("normalMatrix", 1, false, normalMatrix);

			glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		}
		glBindVertexArray(0);

		glStencilFunc(GL_ALWAYS, 1, 0xFF);
		glStencilMask(0xFF);

		// Make sure the object shader has correct matrices before drawing the model
		program.use();
		// Set model matrix for the loaded model (identity or desired transform)
		glm::mat4 modelModel = glm::mat4(1.0f);
		modelModel = glm::translate(modelModel, glm::vec3(0.0f, 0.0f, 0.0f));
		float angle = timeValue * 20.0f;
		modelModel = glm::rotate(modelModel, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
		program.SetUniformMatrix4fv("model", 1, false, modelModel);
		// update view/projection for the program as well
		program.SetUniformMatrix4fv("view", 1, false, view);
		program.SetUniformMatrix4fv("projection", 1, false, projection);
		// normal matrix for lighting
		glm::mat3 modelNormalMatrix = glm::transpose(glm::inverse(glm::mat3(modelModel)));
		program.SetUniformMatrix3fv("normalMatrix", 1, false, modelNormalMatrix);

		ourModel.Draw(program);

		glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
		glStencilMask(0x00);
		glDisable(GL_DEPTH_TEST);

		singleprogram.use();

		glm::mat4 sinModel = glm::mat4(1.0f);
		sinModel = glm::translate(sinModel, glm::vec3(0.0f, 0.0f, 0.0f));
		angle = timeValue * 20.0f;
		sinModel = glm::rotate(sinModel, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
		float scale = 1.1f;
		sinModel = glm::scale(sinModel, glm::vec3(scale, scale, scale));
		// ensure singleprogram also has view/projection set
		singleprogram.SetUniformMatrix4fv("view", 1, false, view);
		singleprogram.SetUniformMatrix4fv("projection", 1, false, projection);
		singleprogram.SetUniformMatrix4fv("model", 1, false, sinModel);

		singleModel.Draw(singleprogram);

		glStencilMask(0xFF);
		glEnable(GL_DEPTH_TEST);

		lightprogram.use();

		lightprogram.SetVec3f("lightColor", lightColor);

		for (int i = 0; i < 4; i++)
		{
			// Rebuild model2 from identity each frame so transforms don't accumulate
			model2 = glm::mat4(1.0f);
			model2 = glm::translate(model2, pointLightPositions[i]);
			model2 = glm::scale(model2, glm::vec3(0.2f));

			// 设置光源的 model、view、projection 矩阵（之前只设置了 model，导致光源未按相机变换显示）
			lightprogram.SetUniformMatrix4fv("model", 1, false, model2);
			lightprogram.SetUniformMatrix4fv("view", 1, false, view);
			lightprogram.SetUniformMatrix4fv("projection", 1, false, projection);

			glBindVertexArray(lightVAO);
			// Draw the light cube using the element array (36 indices)
			glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		}

		glfwSwapBuffers(window);	// glfwSwapBuffers函数会交换颜色缓冲
		glfwPollEvents();			// glfwPollEvents函数检查有没有触发什么事件（比如键盘输入、鼠标移动等）、更新窗口状态，并调用对应的回调函数
	}

	glfwTerminate();
	return 0;
}