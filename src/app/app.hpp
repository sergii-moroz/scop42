#ifndef APP_HPP
#define APP_HPP

#include <glad/glad.h>

#include "bmp.hpp"
#include "camera.hpp"
#include "mesh.hpp"
#include "shader.hpp"
#include "transform.hpp"
#include "window.hpp"

class App {
	public:
		App(Window &window, const Mesh &mesh, const BMP &textureImage);
		~App();

		App(const App &) = delete;
		App& operator=(const App &) = delete;

		void run();

	private:
		void processInput(float deltaTime);
		void renderFrame();
		void initialize();
		void releaseGraphicsResources() noexcept;

		Window &window_;
		const Mesh &mesh_;
		const BMP &textureImage_;
		Shader shader_;
		Camera camera_;
		Transform modelTransform_;
		GLuint vertexArray_ = 0;
		GLuint vertexBuffer_ = 0;
		GLuint elementBuffer_ = 0;
		GLuint texture_ = 0;
		GLsizei indexCount_ = 0;
		bool grayscaleEnabled_ = false;
		bool grayscaleKeyWasDown_ = false;
		bool textureEnabled_ = false;
		bool textureKeyWasDown_ = false;
		float textureMix_ = 0.0f;
};

#endif
