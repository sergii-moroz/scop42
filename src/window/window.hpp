#ifndef WINDOW_HPP
#define WINDOW_HPP

#include<GLFW/glfw3.h>

class Window {
	public:
	Window() = delete;
	~Window();

	Window(const char *title, int width, int height);
	Window(const Window &copy) = delete;
	Window& operator=(const Window &rhs) = delete;

	bool shouldClose() const;
	void swapBuffers() const;
	void pollEvents() const;
	int framebufferWidth() const;
	int framebufferHeight() const;
	GLFWwindow *getPointer() const;

	static void framebufferSizeCallback(GLFWwindow *, int width, int height);

	static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
	// static void scrollCallback(GLFWwindow *window, double xoffset, double yoffset);
	// static void cursorPosCallback(GLFWwindow *, double xPosIn, double yPosIn);

	private:
	GLFWwindow *window_ = nullptr;
	int framebufferWidth_;
	int framebufferHeight_;

	void initGlad();
	void info();
};

#endif
