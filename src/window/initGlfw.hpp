#ifndef INIT_GLFW
#define INIT_GLFW

class InitGlfw {

	public:

	InitGlfw();
	~InitGlfw();

	InitGlfw(const InitGlfw &) = delete;
	InitGlfw & operator=(const InitGlfw &) = delete;

	static void glfwErrorCallback(int code, const char *description);

	private:

	void glfw();

};

#endif
