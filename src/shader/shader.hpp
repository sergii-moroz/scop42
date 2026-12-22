#ifndef SHADER_HPP
#define SHADER_HPP

#include <glad/glad.h>
#include <string>

class Shader {
	public:
		Shader(const char *vertexPath, const char *fragmentPath);
		~Shader();

		// Non-copyable and non-assignable
		Shader(const Shader &) = delete;
		Shader & operator=(const Shader &) = delete;

		// Move constructor and move assignment operator
		Shader(Shader&& other) noexcept;
		Shader& operator=(Shader&& other) noexcept;

		void use();

		void setBool(const std::string &name, bool value) const;
		void setInt(const std::string &name, int value) const;
		void setFloat(const std::string &name, float value) const;

		GLuint id() const { return ID; }

	private:
		static std::string readSourceFile(const char *shaderPath);
		static GLuint compile(GLenum type, const std::string &source);
		static GLuint link(GLuint vertexShader, GLuint fragmentShader);
		GLint uniformLocation(const std::string &name) const;

		GLuint ID = 0;
};

#endif
