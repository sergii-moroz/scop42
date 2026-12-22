#include "shader.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

Shader::Shader(const char *vertexPath, const char *fragmentPath) {
	std::string vertexCode = readSourceFile(vertexPath);
	std::string fragmentCode = readSourceFile(fragmentPath);

	GLuint vertexShader = 0;
	GLuint fragmentShader = 0;
	try {
		vertexShader = compile(GL_VERTEX_SHADER, vertexCode);
		fragmentShader = compile(GL_FRAGMENT_SHADER, fragmentCode);
		ID = link(vertexShader, fragmentShader);
	} catch (...) {
		if (vertexShader) glDeleteShader(vertexShader);
		if (fragmentShader) glDeleteShader(fragmentShader);
		if (ID) glDeleteProgram(ID);
		ID = 0;
		throw;
	}

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

Shader::~Shader() {
	if (ID != 0) {
		glDeleteProgram(ID);
	}
}

Shader::Shader(Shader &&other) noexcept : ID(other.ID) {
	other.ID = 0;
}

Shader& Shader::operator=(Shader &&other) noexcept {
	if (this != &other) {
		if (ID)
			glDeleteProgram(ID);
		ID = other.ID;
		other.ID = 0;
	}
	return *this;
}

std::string Shader::readSourceFile(const char *path) {
	if (path == nullptr) {
		throw std::invalid_argument("Shader file path must not be null");
	}
	std::ifstream file(path, std::ios::in | std::ios::binary);
	if (!file) {
		throw std::runtime_error(std::string("Failed to open shader file: ") + path);
	}
	std::ostringstream contents;
	contents << file.rdbuf();
	if (file.bad()) {
		throw std::runtime_error(std::string("Failed to read shader file: ") + path);
	}
	return contents.str();
}

GLuint Shader::compile(GLenum type, const std::string &source) {
	GLuint shader = glCreateShader(type);
	if (shader == 0) {
		throw std::runtime_error(std::string("Failed to create shader") + (type == GL_VERTEX_SHADER ? " (vertex)" : " (fragment)"));
	}
	const char *src = source.c_str();
	glShaderSource(shader, 1, &src, NULL);
	glCompileShader(shader);

	GLint success = GL_FALSE;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		GLchar infoLog[512] = {};
		glGetShaderInfoLog(shader, sizeof(infoLog), NULL, infoLog);
		glDeleteShader(shader);
		throw std::runtime_error(std::string("Shader compilation failed: ") + infoLog);
	}
	return shader;
}

GLuint Shader::link(GLuint vertexShader, GLuint fragmentShader) {
	GLuint program = glCreateProgram();
	if (program == 0) {
		throw std::runtime_error("Failed to create shader program");
	}
	glAttachShader(program, vertexShader);
	glAttachShader(program, fragmentShader);
	glLinkProgram(program);

	GLint success = GL_FALSE;
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success) {
		GLchar infoLog[512] = {};
		glGetProgramInfoLog(program, sizeof(infoLog), NULL, infoLog);
		glDeleteProgram(program);
		throw std::runtime_error(std::string("Shader program linking failed: ") + infoLog);
	}
	return program;
}

void Shader::use() {
	glUseProgram(ID);
}

void Shader::setBool(const std::string &name, bool value) const {
	glUniform1i(uniformLocation(name), static_cast<int>(value));
}

void Shader::setInt(const std::string &name, int value) const {
	glUniform1i(uniformLocation(name), value);
}

void Shader::setFloat(const std::string &name, float value) const {
	glUniform1f(uniformLocation(name), value);
}

GLint Shader::uniformLocation(const std::string &name) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	if (location == -1) {
		throw std::runtime_error("Shader uniform not found: " + name);
	}
	return location;
}
