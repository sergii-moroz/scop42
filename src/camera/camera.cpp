#include "camera.hpp"

namespace {
constexpr float SPEED = 2.5f;
}

Camera::Camera()
	: position_(0.0f, 0.0f, 3.0f),
	  front_(0.0f, 0.0f, -1.0f),
	  right_(1.0f, 0.0f, 0.0f),
	  up_(0.0f, 1.0f, 0.0f),
	  movementSpeed_(SPEED) {}

void Camera::processKeyboard(CameraMovement direction, float deltaTime) {
	const float distance = movementSpeed_ * deltaTime;
	switch (direction) {
		case FORWARD:
			position_ += front_ * distance;
			break;
		case BACKWARD:
			position_ -= front_ * distance;
			break;
		case LEFT:
			position_ -= right_ * distance;
			break;
		case RIGHT:
			position_ += right_ * distance;
			break;
		case UP:
			position_ += up_ * distance;
			break;
		case DOWN:
			position_ -= up_ * distance;
			break;
	}
}

Matrix4 Camera::getViewMatrix() const {
	return Matrix4::lookAt(position_, position_ + front_, up_);
}
