#include <cmath>
#include <stdexcept>

#include "vector3.hpp"


Vector3::Vector3() : x(0.0f), y(0.0f), z(0.0f) {};
Vector3::Vector3(float x, float y, float z) : x(x), y(y), z(z) {};

Vector3 Vector3::operator+(const Vector3 &other) const {
	Vector3 result = *this;
	result += other;
	return result;
}

Vector3 Vector3::operator-(const Vector3 &other) const {
	Vector3 result = *this;
	result -= other;
	return result;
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

Vector3& Vector3::operator+=(const Vector3 &other) {
	x += other.x;
	y += other.y;
	z += other.z;
	return *this;
}

Vector3& Vector3::operator-=(const Vector3 &other) {
	x -= other.x;
	y -= other.y;
	z -= other.z;
	return *this;
}

float Vector3::length() const {
	return std::sqrt(x * x + y * y + z * z);
}

Vector3 Vector3::normalize(const Vector3 &v) {
	float n = v.length();
	if (n == 0.0f) {
		throw std::runtime_error("Cannot normalize a zero-length Vector3.");
	}
	return Vector3(v.x / n, v.y / n, v.z / n);
}

float Vector3::dot(const Vector3 &v, const Vector3 &w) {
	return v.x * w.x + v.y * w.y + v.z * w.z;
}

Vector3 Vector3::cross(const Vector3 &v, const Vector3 &w) {
	float vx, vy, vz;
	vx = v.y * w.z - v.z * w.y;
	vy = v.z * w.x - v.x * w.z;
	vz = v.x * w.y - v.y * w.x;
	return Vector3(vx, vy, vz);
}
