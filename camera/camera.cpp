#include <cmath>
#include <iostream>

#include "camera.hpp"

namespace {
constexpr float YAW = -90.0f;
constexpr float PITCH = 0.0f;
constexpr float SPEED = 2.5f;
constexpr float SENSITIVITY = 0.1f;
constexpr float ZOOM = 45.0f;
}

Camera::Camera()
	: position(0.0f, 0.0f, 3.0f),
	  front(),
	  up(0.0f, 1.0f, 0.0f),
	  right(),
	  worldUp(0.0f, 1.0f, 0.0f),
	  yaw(YAW),
	  pitch(PITCH),
	  movementSpeed(SPEED),
	  mouseSensitivity(SENSITIVITY),
	  zoom(ZOOM) {
	updateCameraVectors();
}

void Camera::processKeyboard(CameraMovement direction, float deltaTime) {
	float velocity = movementSpeed * deltaTime;
	if (direction == FORWARD)
		position += front * velocity;
	if (direction == BACKWARD)
		position -= front * velocity;
	if (direction == LEFT)
		position -= right * velocity;
	if (direction == RIGHT)
		position += right * velocity;
	if (direction == UP)
		position += up * velocity;
	if (direction == DOWN)
		position -= up * velocity;
}

void Camera::processMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch) {
	xoffset *= mouseSensitivity;
	yoffset *= mouseSensitivity;

	yaw += xoffset;
	pitch += yoffset;

	if (constrainPitch) {
		if (pitch > 89.0f)
			pitch = 89.0f;
		if (pitch < -89.0f)
			pitch = -89.0f;
	}

	updateCameraVectors();
}

void Camera::processMouseScroll(float yoffset) {
	zoom -= (float)yoffset;
	std::cout << "zoom: " << zoom << std::endl;
	if (zoom < 0.001f)
		zoom = 0.001f;
	if (zoom > 1000.0f)
		zoom = 1000.0f;
}

void Camera::updateCameraVectors() {
	Vector3 front;
	float radYaw = yaw * 3.14159265358979323846f / 180.0f;
	float radPitch = pitch * 3.14159265358979323846f / 180.0f;
	front.x = std::cos(radYaw) * std::cos(radPitch);
	front.y = std::sin(radPitch);
	front.z = std::sin(radYaw) * std::cos(radPitch);
	this->front = Vector3::normalize(front);
	right = Vector3::normalize(Vector3::cross(front, worldUp));
	up = Vector3::normalize(Vector3::cross(right, front));
}

Matrix4 Camera::getViewMatrix() const {
	return Matrix4::lookAt(position, position + front, up);
}
