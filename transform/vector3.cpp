#include "vector3.hpp"
#include <stdexcept>

Vector3::Vector3() : x(0.0f), y(0.0f), z(0.0f) {};
Vector3::Vector3(float x, float y, float z) : x(x), y(y), z(z) {};
Vector3::~Vector3() = default;

Vector3 Vector3::operator+(const Vector3 &other) const {
	return Vector3(x + other.x, y + other.y, z + other.z);
}

Vector3 Vector3::operator-(const Vector3 &other) const {
	return Vector3(x - other.x, y - other.y, z - other.z);
}

Vector3 Vector3::operator*(float scalar) const {
	return Vector3(x * scalar, y * scalar, z * scalar);
}

Vector3 Vector3::operator/(float scalar) const {
	if (scalar == 0.0f) {
		throw std::runtime_error("Division by zero in Vector3 division.");
	}
	return Vector3(x / scalar, y / scalar, z / scalar);
}
