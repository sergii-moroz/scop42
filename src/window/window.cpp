#include <iostream>
#include <stdexcept>
#include <glad/glad.h>

#include "window.hpp"

Window::Window(const char *title, int width, int height) : framebufferWidth_(width), framebufferHeight_(height) {
	if (title == nullptr) {
		throw std::invalid_argument("Window title must not be null");
	}
	if (width <= 0 || height <= 0) {
		throw std::invalid_argument("Window dimensions must be positive");
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);

	window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
	if (!window_) {
		throw std::runtime_error("Failed to create GLFW window");
	}

	try {
		glfwMakeContextCurrent(window_);
		glfwGetFramebufferSize(window_, &framebufferWidth_, &framebufferHeight_);
		glfwSwapInterval(1);
		initGlad();
		info();

		glEnable(GL_DEPTH_TEST);
		glViewport(0, 0, framebufferWidth_, framebufferHeight_);

		glfwSetWindowUserPointer(window_, this);
		glfwSetFramebufferSizeCallback(window_, framebufferSizeCallback);
		glfwSetKeyCallback(window_, keyCallback);
	} catch (...) {
		glfwDestroyWindow(window_);
		window_ = nullptr;
		throw;
	}
}

Window::~Window() {
	if (window_) {
		glfwDestroyWindow(window_);
	}
}

void Window::keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods) {
	scancode = scancode;
	mods = mods;

	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
}

void Window::framebufferSizeCallback(GLFWwindow *window, int width, int height) {
	glViewport(0, 0, width, height);

	Window *self = static_cast<Window*>(glfwGetWindowUserPointer(window));
	if (self) {
		self->framebufferWidth_ = width;
		self->framebufferHeight_ = height;
	}
}

void Window::initGlad() {
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("Failed to initialize GLAD");
	}
}

void Window::info() {
	const GLubyte *version = glGetString(GL_VERSION);
	const GLubyte *shadingLanguageVersion = glGetString(GL_SHADING_LANGUAGE_VERSION);
	const GLubyte *vendor = glGetString(GL_VENDOR);
	const GLubyte *renderer = glGetString(GL_RENDERER);
	if (version == nullptr || shadingLanguageVersion == nullptr
		|| vendor == nullptr || renderer == nullptr) {
		throw std::runtime_error("Failed to query OpenGL information");
	}
	std::cout << "OpenGL Version: " << reinterpret_cast<const char *>(version) << std::endl;
	std::cout << "GLSL Version: " << reinterpret_cast<const char *>(shadingLanguageVersion) << std::endl;
	std::cout << "Vendor: " << reinterpret_cast<const char *>(vendor) << std::endl;
	std::cout << "Renderer: " << reinterpret_cast<const char *>(renderer) << std::endl;
}

bool Window::shouldClose() const {
	return glfwWindowShouldClose(window_);
}

void Window::swapBuffers() const {
	glfwSwapBuffers(window_);
}

void Window::pollEvents() const {
	glfwPollEvents();
}

int Window::framebufferWidth() const {
	return framebufferWidth_;
}

int Window::framebufferHeight() const {
	return framebufferHeight_;
}

GLFWwindow *Window::getPointer() const {
	return window_;
}
