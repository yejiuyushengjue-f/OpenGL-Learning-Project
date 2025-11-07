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

	glfwSetCursorPosCallback(window, mouse_callback);			// 注册鼠标位置移动回调函数

	glfwSetScrollCallback(window, scroll_callback);				// 注册缩放回调函数

	// GLAD是用来管理OpenGL的函数指针的，所以在调用任何OpenGL的函数之前我们需要初始化GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))	// 给GLAD传入了用来加载系统相关的OpenGL函数指针地址的函数
	{															// GLFW给我们的是glfwGetProcAddress，它根据我们编译的系统定义了正确的函数
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// 使用所封装的 Shader 类创建一个 Shader program
	Shader program("Shader/vertex.shader", "Shader/fragment.shader");

	// 使用顶点缓冲对象（VBO）向OpenGL中传入顶点数据
	float vertices[] = {
		// 位置坐标 (x, y, z)      颜色 (r, g, b)       纹理坐标 (s, t)
		// 前面 (Z = -0.5)
		-0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,  // 0
		 0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,  // 1
		 0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,  // 2
		-0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 1.0f,  // 3

		// 后面 (Z = 0.5)
		-0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,  // 4
		 0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,  // 5
		 0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,  // 6
		-0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 1.0f,  // 7

		// 左面 (X = -0.5)
		-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 1.0f,  0.0f, 1.0f,  // 8 (与顶点0位置相同，但颜色纹理不同)
		-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,  // 9 (与顶点3位置相同，但颜色纹理不同)
		-0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,  // 10 (与顶点7位置相同，但颜色纹理不同)
		-0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 0.0f,  // 11 (与顶点4位置相同，但颜色纹理不同)

		// 右面 (X = 0.5)
		 0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 1.0f,  0.0f, 1.0f,  // 12 (与顶点1位置相同，但颜色纹理不同)
		 0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,  1.0f, 1.0f,  // 13 (与顶点2位置相同，但颜色纹理不同)
		 0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,  1.0f, 0.0f,  // 14 (与顶点6位置相同，但颜色纹理不同)
		 0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 0.0f,  // 15 (与顶点5位置相同，但颜色纹理不同)

		 // 底面 (Y = -0.5)
		 -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,  0.0f, 1.0f,  // 16 (与顶点0位置相同，但颜色纹理不同)
		  0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,  // 17 (与顶点1位置相同，但颜色纹理不同)
		  0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.0f,  1.0f, 0.0f,  // 18 (与顶点5位置相同，但颜色纹理不同)
		 -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 0.0f,  // 19 (与顶点4位置相同，但颜色纹理不同)

		 // 顶面 (Y = 0.5)
		 -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f,  0.0f, 1.0f,  // 20 (与顶点3位置相同，但颜色纹理不同)
		  0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,  // 21 (与顶点2位置相同，但颜色纹理不同)
		  0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,  1.0f, 0.0f,  // 22 (与顶点6位置相同，但颜色纹理不同)
		 -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 0.0f   // 23 (与顶点7位置相同，但颜色纹理不同)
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

	glm::vec3 cubePositions[] = {
		glm::vec3(0.0f,  0.0f,  0.0f),
		glm::vec3(2.0f,  5.0f, -15.0f),
		glm::vec3(-1.5f, -2.2f, -2.5f),
		glm::vec3(-3.8f, -2.0f, -12.3f),
		glm::vec3(2.4f, -0.4f, -3.5f),
		glm::vec3(-1.7f,  3.0f, -7.5f),
		glm::vec3(1.3f, -2.0f, -2.5f),
		glm::vec3(1.5f,  2.0f, -2.5f),
		glm::vec3(1.5f,  0.2f, -1.5f),
		glm::vec3(-1.3f,  1.0f, -1.5f)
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

	// 颜色属性
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// 纹理坐标属性
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	// OpenGL 测试
	int nrAttributes;
	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
	std::cout << "Maximum nr of vertex attributes supported: " << nrAttributes << std::endl;

	GLint maxCombined;
	glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxCombined);
	std::cout << "Maximum n of texture supported：" << maxCombined << std::endl;

	glm::vec4 vec(1.0f, 0.0f, 0.0f, 1.0f);
	glm::mat4 trans1 = glm::mat4(1.0f);
	trans1 = glm::translate(trans1, glm::vec3(1.0f, 1.0f, 0.0f));		// translate() 函数为平移变换函数，会对指定矩阵进行指定向量的平移变换
	vec = trans1 * vec;
	std::cout << vec.x << " " << vec.y << " " << vec.z << " " << std::endl;

	// 生成纹理
	Texture texture1("res/container.jpg", "texture1", GL_TEXTURE_2D);
	Texture texture2("res/awesomeface.png", "texture2", GL_TEXTURE_2D);

	float borderColor[] = { 1.0f, 1.0f, 1.0f, 0.5f };
	texture1.SetTexture(GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER, borderColor);	// 设置纹理环绕方式

	program.use();
	texture1.BindToUnit(program, 0);	// 绑定纹理前必须启用 shader program
	texture2.BindToUnit(program, 1);

	glm::mat4 model = glm::mat4(1.0f);
	model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	glm::mat4 projection = glm::mat4(1.0f);

	glEnable(GL_DEPTH_TEST);

	while (!glfwWindowShouldClose(window))	// glfwWindowShouldClose函数在我们每次循环的开始前检查一次GLFW是否被要求退出，如果是的话，该函数返回true，渲染循环将停止运行
	{
		processInput(window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);	// glClearColor函数是一个状态设置函数，设置清空屏幕所用的颜色
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);			// glClear函数则是一个状态使用的函数，清除颜色缓冲之后，整个颜色缓冲都会被填充为glClearColor里所设置的颜色

		float timeValue = glfwGetTime();

		deltaTime = timeValue - lastFrame;
		lastFrame = timeValue;

		// 更新一个uniform之前你必须先使用程序
		program.SetUniform4f("addColor", sin(timeValue), -cos(timeValue), sin(timeValue - PI /2),1.0f);
		program.SetFloat("xOffset", sin(timeValue) * 0.5f);
		
		glm::mat4 view = camera.GetViewMatrix();
		program.SetUniformMatrix4fv("view", 1, false, view);

		projection = glm::perspective(glm::radians(camera.GetFov()), 800.0f / 600.0f, 0.1f, 100.0f);
		program.SetUniformMatrix4fv("projection", 1, false, projection);

		texture1.Use();
		texture2.Use();

		program.SetFloat("mixValue", mixValue);

		glBindVertexArray(VAO);
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);	// 使用线框模式绘制
		for (int i = 0; i < 10; i++)
		{
			model = glm::mat4(1.0f);
			model = glm::translate(model, cubePositions[i]);
			float angle = 20.0f * i;
			if (i == 0 || i % 3 == 0)
				angle += timeValue * 50.0f;
			model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
			program.SetUniformMatrix4fv("model", 1, false, model);

			glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		}
		glBindVertexArray(0);

		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		glfwSwapBuffers(window);	// glfwSwapBuffers函数会交换颜色缓冲
		glfwPollEvents();			// glfwPollEvents函数检查有没有触发什么事件（比如键盘输入、鼠标移动等）、更新窗口状态，并调用对应的回调函数
	}

	glfwTerminate();
	return 0;
}