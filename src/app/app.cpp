#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {
const float OBJECT_MOVE_SPEED = 1.5f;
const float OBJECT_ROTATE_SPEED = 50.0f;
const float TEXTURE_TRANSITION_SPEED = 2.0f;
const float CAMERA_FIELD_OF_VIEW = 45.0f;

void checkOpenGLError(const char *operation) {
	const GLenum error = glGetError();
	if (error != GL_NO_ERROR) {
		std::ostringstream message;
		message << operation << " failed with OpenGL error 0x"
			<< std::hex << error;
		throw std::runtime_error(message.str());
	}
}
}

App::App(Window &window, const Mesh &mesh, const BMP &textureImage)
	: window_(window),
	  mesh_(mesh),
	  textureImage_(textureImage),
	  shader_("resources/shaders/vertex.glsl", "resources/shaders/fragment.glsl") {
	try {
		initialize();
	} catch (...) {
		releaseGraphicsResources();
		throw;
	}
}

void App::initialize() {
	const std::vector<Vertex> &vertices = mesh_.getVertices();
	const std::vector<unsigned int> &indices = mesh_.getIndices();
	if (vertices.empty() || indices.empty()) {
		throw std::runtime_error("Cannot create app with an empty mesh");
	}
	if (indices.size() > static_cast<size_t>(std::numeric_limits<GLsizei>::max())) {
		throw std::runtime_error("Mesh has too many indices to draw");
	}
	const size_t maxBufferSize =
		static_cast<size_t>(std::numeric_limits<GLsizeiptr>::max());
	if (vertices.size() > maxBufferSize / sizeof(Vertex)
		|| indices.size() > maxBufferSize / sizeof(unsigned int)) {
		throw std::runtime_error("Mesh buffers are too large for OpenGL");
	}
	if (textureImage_.getData() == nullptr) {
		throw std::runtime_error("Cannot create app with an empty texture");
	}
	indexCount_ = static_cast<GLsizei>(indices.size());

	glGenVertexArrays(1, &vertexArray_);
	glGenBuffers(1, &vertexBuffer_);
	glGenBuffers(1, &elementBuffer_);
	if (vertexArray_ == 0 || vertexBuffer_ == 0 || elementBuffer_ == 0) {
		throw std::runtime_error("Failed to create OpenGL mesh buffers");
	}
	glBindVertexArray(vertexArray_);

	glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer_);
	glBufferData(
		GL_ARRAY_BUFFER,
		static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
		vertices.data(),
		GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBuffer_);
	glBufferData(
		GL_ELEMENT_ARRAY_BUFFER,
		static_cast<GLsizeiptr>(indices.size() * sizeof(unsigned int)),
		indices.data(),
		GL_STATIC_DRAW);

	const GLsizei vertexStride = static_cast<GLsizei>(sizeof(Vertex));
	glVertexAttribPointer(
		0, 3, GL_FLOAT, GL_FALSE, vertexStride,
		reinterpret_cast<void*>(offsetof(Vertex, position)));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(
		1, 2, GL_FLOAT, GL_FALSE, vertexStride,
		reinterpret_cast<void*>(offsetof(Vertex, texCoord)));
	glEnableVertexAttribArray(1);
	glVertexAttribIPointer(
		2, 1, GL_UNSIGNED_INT, vertexStride,
		reinterpret_cast<void*>(offsetof(Vertex, faceId)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(
		3, 3, GL_FLOAT, GL_FALSE, vertexStride,
		reinterpret_cast<void*>(offsetof(Vertex, normal)));
	glEnableVertexAttribArray(3);
	glBindVertexArray(0);
	checkOpenGLError("OpenGL mesh buffer setup");

	glGenTextures(1, &texture_);
	if (texture_ == 0) {
		throw std::runtime_error("Failed to create OpenGL texture");
	}
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture_);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(
		GL_TEXTURE_2D, 0, GL_RGB,
		textureImage_.getWidth(), textureImage_.getHeight(), 0,
		GL_RGB, GL_UNSIGNED_BYTE, textureImage_.getData());
	glGenerateMipmap(GL_TEXTURE_2D);
	checkOpenGLError("OpenGL texture setup");

	shader_.use();
	shader_.setInt("ourTexture", 0);

	const Vector3 &firstPosition = vertices.front().position;
	Vector3 minimum = firstPosition;
	Vector3 maximum = firstPosition;
	for (const Vertex &vertex : vertices) {
		minimum.x = std::min(minimum.x, vertex.position.x);
		minimum.y = std::min(minimum.y, vertex.position.y);
		minimum.z = std::min(minimum.z, vertex.position.z);
		maximum.x = std::max(maximum.x, vertex.position.x);
		maximum.y = std::max(maximum.y, vertex.position.y);
		maximum.z = std::max(maximum.z, vertex.position.z);
	}
	modelTransform_.setPivot(Vector3(
		(maximum.x + minimum.x) * 0.5f,
		(maximum.y + minimum.y) * 0.5f,
		(maximum.z + minimum.z) * 0.5f));
}

App::~App() {
	releaseGraphicsResources();
}

void App::releaseGraphicsResources() noexcept {
	if (texture_ != 0) {
		glDeleteTextures(1, &texture_);
		texture_ = 0;
	}
	if (elementBuffer_ != 0) {
		glDeleteBuffers(1, &elementBuffer_);
		elementBuffer_ = 0;
	}
	if (vertexBuffer_ != 0) {
		glDeleteBuffers(1, &vertexBuffer_);
		vertexBuffer_ = 0;
	}
	if (vertexArray_ != 0) {
		glDeleteVertexArrays(1, &vertexArray_);
		vertexArray_ = 0;
	}
}

void App::run() {
	float lastFrame = static_cast<float>(glfwGetTime());
	while (!window_.shouldClose()) {
		const float currentFrame = static_cast<float>(glfwGetTime());
		const float deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		processInput(deltaTime);
		const float targetTextureMix = textureEnabled_ ? 1.0f : 0.0f;
		const float transitionStep = TEXTURE_TRANSITION_SPEED * deltaTime;
		if (textureMix_ < targetTextureMix) {
			textureMix_ = std::min(textureMix_ + transitionStep, targetTextureMix);
		} else {
			textureMix_ = std::max(textureMix_ - transitionStep, targetTextureMix);
		}

		if (window_.framebufferWidth() == 0 || window_.framebufferHeight() == 0) {
			window_.pollEvents();
			continue;
		}

		renderFrame();
		window_.swapBuffers();
		window_.pollEvents();
	}
}

void App::processInput(float deltaTime) {
	GLFWwindow *window = window_.getPointer();
	const float objectMoveDistance = OBJECT_MOVE_SPEED * deltaTime;
	const float objectRotateAngle = OBJECT_ROTATE_SPEED * deltaTime;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera_.processKeyboard(FORWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera_.processKeyboard(BACKWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera_.processKeyboard(LEFT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera_.processKeyboard(RIGHT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
		camera_.processKeyboard(UP, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		camera_.processKeyboard(DOWN, deltaTime);

	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		modelTransform_.translate(0.0f, objectMoveDistance, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		modelTransform_.translate(0.0f, -objectMoveDistance, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
		modelTransform_.translate(-objectMoveDistance, 0.0f, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
		modelTransform_.translate(objectMoveDistance, 0.0f, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS)
		modelTransform_.translate(0.0f, 0.0f, objectMoveDistance);
	if (glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
		modelTransform_.translate(0.0f, 0.0f, -objectMoveDistance);

	if (glfwGetKey(window, GLFW_KEY_DELETE) == GLFW_PRESS)
		modelTransform_.rotate(0.0f, -objectRotateAngle, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_PAGE_DOWN) == GLFW_PRESS)
		modelTransform_.rotate(0.0f, objectRotateAngle, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_HOME) == GLFW_PRESS)
		modelTransform_.rotate(objectRotateAngle, 0.0f, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_END) == GLFW_PRESS)
		modelTransform_.rotate(-objectRotateAngle, 0.0f, 0.0f);
	if (glfwGetKey(window, GLFW_KEY_INSERT) == GLFW_PRESS)
		modelTransform_.rotate(0.0f, 0.0f, -objectRotateAngle);
	if (glfwGetKey(window, GLFW_KEY_PAGE_UP) == GLFW_PRESS)
		modelTransform_.rotate(0.0f, 0.0f, objectRotateAngle);
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		modelTransform_.reset();

	const bool textureKeyDown = glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS;
	if (textureKeyDown && !textureKeyWasDown_) {
		textureEnabled_ = !textureEnabled_;
	}
	textureKeyWasDown_ = textureKeyDown;

	const bool grayscaleKeyDown = glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS;
	if (grayscaleKeyDown && !grayscaleKeyWasDown_) {
		grayscaleEnabled_ = !grayscaleEnabled_;
	}
	grayscaleKeyWasDown_ = grayscaleKeyDown;
}

void App::renderFrame() {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	shader_.use();
	shader_.setFloat("textureMix", textureMix_);
	shader_.setBool("grayscaleMode", grayscaleEnabled_);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture_);

	const float aspectRatio =
		static_cast<float>(window_.framebufferWidth())
		/ static_cast<float>(window_.framebufferHeight());
	const Matrix4 modelMatrix = modelTransform_.getModelMatrix();
	const Matrix4 viewMatrix = camera_.getViewMatrix();
	const Matrix4 projectionMatrix =
		Matrix4::perspective(CAMERA_FIELD_OF_VIEW, aspectRatio, 0.1f, 100.0f);

	const GLint modelLocation = glGetUniformLocation(shader_.id(), "model");
	const GLint viewLocation = glGetUniformLocation(shader_.id(), "view");
	const GLint projectionLocation = glGetUniformLocation(shader_.id(), "projection");
	if (modelLocation == -1 || viewLocation == -1 || projectionLocation == -1) {
		throw std::runtime_error("Required transform uniform is missing from the shader");
	}
	glUniformMatrix4fv(modelLocation, 1, GL_TRUE, &modelMatrix.data[0][0]);
	glUniformMatrix4fv(viewLocation, 1, GL_TRUE, &viewMatrix.data[0][0]);
	glUniformMatrix4fv(projectionLocation, 1, GL_TRUE, &projectionMatrix.data[0][0]);

	glBindVertexArray(vertexArray_);
	glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}
