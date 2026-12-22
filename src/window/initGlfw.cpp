#include <iostream>
#include <stdexcept>
#include <GLFW/glfw3.h>

#include "initGlfw.hpp"

InitGlfw::InitGlfw() {
	glfwSetErrorCallback(glfwErrorCallback);

	if (glfwInit() != GLFW_TRUE) {
		glfwTerminate();
		throw std::runtime_error("Failed to initialize GLFW");
	}
}

InitGlfw::~InitGlfw() {
	glfwTerminate();
}

void InitGlfw::glfwErrorCallback(int code, const char *desc) {
	std::cerr << "ERROR::GLFW::" << code << "::" << desc << std::endl;
}
