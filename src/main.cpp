#include <iostream>
#include <GLFW/glfw3.h>

int main() {
	glfwSetErrorCallback([](int code, const char *desc){
		std::cerr << "GLFW Error " << code << ": " << desc << std::endl;
	});

	if (!glfwInit()) {
		std::cout << "Error";
		exit(EXIT_FAILURE);
	}

	GLFWwindow *window = glfwCreateWindow(800, 600, "Scop", 0, 0);
	if (!window) {
		std::cout << "Window creation error" << std::endl;
		glfwTerminate();
		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);

	while (!glfwWindowShouldClose(window)) {
		glClearColor(1.0, 0.0, 0.0, 0);
		glClear(GL_COLOR_BUFFER_BIT);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();

	std::cout << "Hello World!" << std::endl;
	return EXIT_SUCCESS;
}
