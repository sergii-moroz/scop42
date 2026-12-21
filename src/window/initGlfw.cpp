#include <iostream>
#include <stdexcept>
#include <GLFW/glfw3.h>

#include "InitGlfw.hpp"

InitGlfw::InitGlfw() {
	glfwSetErrorCallback(glfwErrorCallback);

	if (glfwInit() != GLFW_TRUE) {
		throw std::runtime_error("Failed to initialize GLFW");
	}
}

InitGlfw::~InitGlfw() {
	glfwTerminate();
}

void InitGlfw::glfwErrorCallback(int code, const char *desc) {
	std::cerr << "ERROR::GLFW::" << code << "::" << desc << std::endl;
}

InitGlfw::InitGlfw(const InitGlfw &) = delete;
InitGlfw & InitGlfw::operator=(const InitGlfw &) = delete;
