#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>

#include "shader.hpp"
#include "bmp.hpp"
#include "transform.hpp"
#include "camera.hpp"

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;
const char *WINDOW_TITLE = "Scop";
int framebufferWidth = 0;
int framebufferHeight = 0;

// camera
Camera camera;

float lastX = WINDOW_WIDTH / 2.0f;
float lastY = WINDOW_HEIGHT / 2.0f;
bool firstMouse = true; // ??? replace with mouse enter event

float deltaTime = 0.0f;
float lastFrame = 0.0f;

void processInput(GLFWwindow *window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

int main() {
	glfwSetErrorCallback([](int code, const char *desc){
		std::cerr << "GLFW Error " << code << ": " << desc << std::endl;
	});

	if (!glfwInit()) {
		std::cout << "Error";
		exit(EXIT_FAILURE);
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);

	GLFWwindow *window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, NULL, NULL);
	if (!window) {
		std::cout << "Window creation error" << std::endl;
		glfwTerminate();
		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);
	glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
	glfwSwapInterval(1);

	// glad: load all OpenGL function pointers
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD" << std::endl;
		glfwDestroyWindow(window);
		glfwTerminate();
		return EXIT_FAILURE;
	}

	glEnable(GL_DEPTH_TEST);
	glViewport(0, 0, framebufferWidth, framebufferHeight);

	glfwSetFramebufferSizeCallback(window, [](GLFWwindow *, int width, int height) {
		glViewport(0, 0, width, height);
		framebufferWidth = width;
		framebufferHeight = height;
	});
	glfwSetCursorPosCallback(window, [](GLFWwindow *, double xPosIn, double yPosIn) {
		float xpos = static_cast<float>(xPosIn);
		float ypos = static_cast<float>(yPosIn);

		if (firstMouse) {
			lastX = xpos;
			lastY = ypos;
			firstMouse = false;
		}

		float xoffset = xpos - lastX;
		float yoffset = ypos - lastY;

		lastX = xpos;
		lastY = ypos;

		camera.processMouseMovement(xoffset, yoffset);
	});
	glfwSetScrollCallback(window, [](GLFWwindow *, double, double yoffset){
		camera.processMouseScroll(static_cast<float>(yoffset));
	});

	std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
	std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;
	std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
	int nrAttributes;
	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
	std::cout << "Maximum number of vertex attributes supported: " << nrAttributes << std::endl;

	{
		Shader shader("resources/shaders/vertex.glsl", "resources/shaders/fragment.glsl");

		float vertecies[] = {
			// simple triangle
			// positions					// colors						// texture coords
			// 	0.5f,  0.5f, 0.0f,	1.0f, 0.0f, 0.0f,		1.0f, 1.0f, // top right
			// 	0.5f, -0.5f, 0.0f,	0.0f, 1.0f, 0.0f,		1.0f, 0.0f, // bottom right
			// -0.5f, -0.5f, 0.0f,		0.0f, 0.0f, 1.0f,		0.0f, 0.0f, // bottom left
			// -0.5f,  0.5f, 0.0f,		1.0f, 1.0f, 0.0f,		0.0f, 1.0f  // top left
			-0.5f, -0.5f, -0.5f,	1.0f, 0.0f, 0.0f,		0.0f, 0.0f,
			0.5f, -0.5f, -0.5f,		1.0f, 0.0f, 0.0f,		1.0f, 0.0f,
			0.5f,  0.5f, -0.5f,		1.0f, 0.0f, 0.0f,		1.0f, 1.0f,
			0.5f,  0.5f, -0.5f,		1.0f, 0.0f, 0.0f,		1.0f, 1.0f,
			-0.5f,  0.5f, -0.5f,	1.0f, 0.0f, 0.0f,		0.0f, 1.0f,
			-0.5f, -0.5f, -0.5f,	1.0f, 0.0f, 0.0f,		0.0f, 0.0f,

			-0.5f, -0.5f,  0.5f,		0.0f, 1.0f, 0.0f,		0.0f, 0.0f,
			0.5f, -0.5f,  0.5f,			0.0f, 1.0f, 0.0f,		1.0f, 0.0f,
			0.5f,  0.5f,  0.5f,			0.0f, 1.0f, 0.0f,		1.0f, 1.0f,
			0.5f,  0.5f,  0.5f,			0.0f, 1.0f, 0.0f,		1.0f, 1.0f,
			-0.5f,  0.5f,  0.5f,		0.0f, 1.0f, 0.0f,		0.0f, 1.0f,
			-0.5f, -0.5f,  0.5f,		0.0f, 1.0f, 0.0f,		0.0f, 0.0f,

			-0.5f,  0.5f,  0.5f,		0.0f, 0.0f, 1.0f,		1.0f, 0.0f,
			-0.5f,  0.5f, -0.5f,		0.0f, 0.0f, 1.0f,		1.0f, 1.0f,
			-0.5f, -0.5f, -0.5f,		0.0f, 0.0f, 1.0f,		0.0f, 1.0f,
			-0.5f, -0.5f, -0.5f,		0.0f, 0.0f, 1.0f,		0.0f, 1.0f,
			-0.5f, -0.5f,  0.5f,		0.0f, 0.0f, 1.0f,		0.0f, 0.0f,
			-0.5f,  0.5f,  0.5f,		0.0f, 0.0f, 1.0f,		1.0f, 0.0f,

			0.5f,  0.5f,  0.5f,		1.0f, 1.0f, 0.0f,		1.0f, 0.0f,
			0.5f,  0.5f, -0.5f,		1.0f, 1.0f, 0.0f,		1.0f, 1.0f,
			0.5f, -0.5f, -0.5f,		1.0f, 1.0f, 0.0f,		0.0f, 1.0f,
			0.5f, -0.5f, -0.5f,		1.0f, 1.0f, 0.0f,		0.0f, 1.0f,
			0.5f, -0.5f,  0.5f,		1.0f, 1.0f, 0.0f,		0.0f, 0.0f,
			0.5f,  0.5f,  0.5f,		1.0f, 1.0f, 0.0f,		1.0f, 0.0f,

			-0.5f, -0.5f, -0.5f,		1.0f, 0.0f, 1.0f,		0.0f, 1.0f,
			0.5f, -0.5f, -0.5f,			1.0f, 0.0f, 1.0f,		1.0f, 1.0f,
			0.5f, -0.5f,  0.5f,			1.0f, 0.0f, 1.0f,		1.0f, 0.0f,
			0.5f, -0.5f,  0.5f,			1.0f, 0.0f, 1.0f,		1.0f, 0.0f,
			-0.5f, -0.5f,  0.5f,		1.0f, 0.0f, 1.0f,		0.0f, 0.0f,
			-0.5f, -0.5f, -0.5f,		1.0f, 0.0f, 1.0f,		0.0f, 1.0f,

			-0.5f,  0.5f, -0.5f,		0.0f, 1.0f, 1.0f,		0.0f, 1.0f,
			0.5f,  0.5f, -0.5f,		0.0f, 1.0f, 1.0f,		1.0f, 1.0f,
			0.5f,  0.5f,  0.5f,		0.0f, 1.0f, 1.0f,		1.0f, 0.0f,
			0.5f,  0.5f,  0.5f,		0.0f, 1.0f, 1.0f,		1.0f, 0.0f,
			-0.5f,  0.5f,  0.5f,		0.0f, 1.0f, 1.0f,		0.0f, 0.0f,
			-0.5f,  0.5f, -0.5f,		0.0f, 1.0f, 1.0f,		0.0f, 1.0f
		};

		// unsigned int indeces[] = {
		// 	0, 1, 3,
		// 	1, 2, 3
		// };

		GLuint VBO, VAO; //, EBO;
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);
		// glGenBuffers(1, &EBO);

		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertecies), vertecies, GL_STATIC_DRAW);

		// glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		// glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indeces), indeces, GL_STATIC_DRAW);

		// position attribute
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		// color attribute
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(1);

		// texture coord attribute
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
		glEnableVertexAttribArray(2);

		// load and create a texture
		// -------------------------
		unsigned int texture;
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		// set the texture wrapping parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		// set the texture filtering parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		// load image, create texture and generate mipmaps
		BMP bmp("resources/textures/arrow_down.bmp");
		// int width, height, nrChannels;
		std::cout << "Texture width: " << bmp.getWidth() << ", height: " << bmp.getHeight() << std::endl;
		std::cout << "Texture data pointer: " << static_cast<const void*>(bmp.getData()) << std::endl;
		std::cout << "Texture data size: " << bmp.getWidth() * bmp.getHeight() * 3 << " bytes" << std::endl;
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bmp.getWidth(), bmp.getHeight(), 0, GL_RGB, GL_UNSIGNED_BYTE, bmp.getData());
		glGenerateMipmap(GL_TEXTURE_2D);


		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

		while (!glfwWindowShouldClose(window)) {

			// per-frame time
			float currentFrame = static_cast<float>(glfwGetTime());
			deltaTime = currentFrame - lastFrame;
			lastFrame = currentFrame;

			// input
			// -----
			processInput(window);

			// render
			// ------
			glClearColor(0.f, 0.f, 0.f, 0.f);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			// bind texture
			glBindTexture(GL_TEXTURE_2D, texture);

			// create transformations
			// Transform transform;
			// transform.translate(0.5f, -0.5f, 0.0f);
			// transform.rotate(0.0f, 0.0f, (float)glfwGetTime() * 10.0f); // rotate over time
			// Matrix4 modelMatrix = transform.getModelMatrix();

			// activate shader
			shader.use();

			// create transformations
			Transform modelTransform;
			modelTransform.rotate(10.0f * (float)glfwGetTime(), 10.0f * (float)glfwGetTime(), 0.0f);
			Matrix4 modelMatrix = modelTransform.getModelMatrix();

			// Transform viewTransform;
			// viewTransform.translate(0.0f, 0.0f, -3.0f);
			// Matrix4 viewMatrix = viewTransform.getModelMatrix();

			Matrix4 projectionMatrix = Matrix4::perspective(camera.zoom, (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT, 0.1f, 100.0f);
			Matrix4 viewMatrix = camera.getViewMatrix();



			// get the uniform location and set the model matrix
			GLint modelLoc = glGetUniformLocation(shader.id(), "model");
			GLint viewLoc = glGetUniformLocation(shader.id(), "view");
			GLint projectionLoc = glGetUniformLocation(shader.id(), "projection");

			glUniformMatrix4fv(modelLoc, 1, GL_TRUE, &modelMatrix.data[0][0]);
			glUniformMatrix4fv(viewLoc, 1, GL_TRUE, &viewMatrix.data[0][0]);
			glUniformMatrix4fv(projectionLoc, 1, GL_TRUE, &projectionMatrix.data[0][0]);

			glBindVertexArray(VAO);
			glDrawArrays(GL_TRIANGLES, 0, 36);
			// glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

			glfwSwapBuffers(window);
			glfwPollEvents();
		}

		glDeleteVertexArrays(1, &VAO);
		glDeleteBuffers(1, &VBO);
		// glDeleteBuffers(1, &EBO);
		// glDeleteProgram(shaderProgram);
	}

	glfwDestroyWindow(window);
	std::cout << "Exiting..." << std::endl;
	glfwTerminate();
	std::cout << "Exited successfully" << std::endl;

	return EXIT_SUCCESS;
}
