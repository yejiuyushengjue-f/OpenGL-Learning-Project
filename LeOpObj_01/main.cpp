#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

const char* vertexShaderSource = 
	"#version 330 core\n"
	"layout(location = 0) in vec3 aPos;\n"
	"\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0f);\n"
	"}\0";

const char* fragmentShaderSource = 
	"#version 330 core\n"
	"out vec4 FragColor;\n"
	"\n"
	"void main()\n"
	"{\n"
	"	FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
	"}\0";

const char* fragmentShaderSourceBlue = 
	"#version 330 core\n"
	"out vec4 FragColor;\n"
	"\n"
	"void main()\n"
	"{\n"
	"	FragColor = vec4(0.53f, 0.8f, 0.98f, 0.2f);\n"
	"}\0";

void frame_buffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);		// glViewport函数前两个参数控制窗口左下角的位置。第三个和第四个参数控制渲染窗口的宽度和高度（像素）
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)	// 如果没有按下，glfwGetKey将会返回GLFW_RELEASE
		glfwSetWindowShouldClose(window, true);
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

	// GLAD是用来管理OpenGL的函数指针的，所以在调用任何OpenGL的函数之前我们需要初始化GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))	// 给GLAD传入了用来加载系统相关的OpenGL函数指针地址的函数
	{															// GLFW给我们的是glfwGetProcAddress，它根据我们编译的系统定义了正确的函数
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// 创建并编译着色器
	unsigned int vertexShader;	// 顶点着色器对象
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);	// 把顶点着色器源码附加到着色器对象上
	glCompileShader(vertexShader);

	int success;
	char infoLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int fragmentShader;	// 片段着色器对象
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);

	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int fragmentShaderBlue = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShaderBlue, 1, &fragmentShaderSourceBlue, NULL);
	glCompileShader(fragmentShaderBlue);
	glGetShaderiv(fragmentShaderBlue, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShaderBlue, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	// 创建着色器程序对象并链接着色器至程序
	unsigned int shaderProgram;
	shaderProgram = glCreateProgram();	// 创建一个程序，并返回新创建程序对象的ID引用
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
		std::cout << "ERROR::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
	}
	glDeleteShader(vertexShader);	// 删除着色器对象
	glDeleteShader(fragmentShader);

	unsigned int shaderProgramBlue = glCreateProgram();
	glAttachShader(shaderProgramBlue, vertexShader);
	glAttachShader(shaderProgramBlue, fragmentShaderBlue);
	glLinkProgram(shaderProgramBlue);
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
		std::cout << "ERROR::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
	}

	// 使用顶点缓冲对象（VBO）向OpenGL中传入顶点数据
	float vertices[] = {
		 0.5f,  0.5f, 0.0f,		// 右上角
		 0.5f, -0.5f, 0.0f,		// 右下角
		-0.5f, -0.5f, 0.0f,		// 左下角
		-0.5f,  0.5f, 0.0f,		// 左上角
		0.75f,  0.5f, 0.0f,
		-0.75f, 0.5f, 0.0f,
		 0.0f, 0.75f, 0.0f
	};

	unsigned int indices[] = {
		0, 1, 3,	// 第一个三角形
		1, 2, 3,	// 第二个三角形
		0, 1, 4,
		2, 3, 5,
		0, 3, 6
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
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);	// 以顶点属性位置值作为参数，启用顶点属性

	// 使用程序对象
	glUseProgram(shaderProgram);	// 激活该程序对象

	while (!glfwWindowShouldClose(window))	// glfwWindowShouldClose函数在我们每次循环的开始前检查一次GLFW是否被要求退出，如果是的话，该函数返回true，渲染循环将停止运行
	{
		processInput(window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);	// glClearColor函数是一个状态设置函数，设置清空屏幕所用的颜色
		glClear(GL_COLOR_BUFFER_BIT);			// glClear函数则是一个状态使用的函数，清除颜色缓冲之后，整个颜色缓冲都会被填充为glClearColor里所设置的颜色

		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);	// 使用线框模式绘制
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);

		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		glUseProgram(shaderProgramBlue);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_INT, (void*)(sizeof(unsigned int) * 6));
		glBindVertexArray(0);

		glfwSwapBuffers(window);	// glfwSwapBuffers函数会交换颜色缓冲
		glfwPollEvents();			// glfwPollEvents函数检查有没有触发什么事件（比如键盘输入、鼠标移动等）、更新窗口状态，并调用对应的回调函数
	}

	glfwTerminate();
	return 0;
}