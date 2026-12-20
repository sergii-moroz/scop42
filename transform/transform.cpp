#include "transform.hpp"

Transform::Transform()
	: position(0.0f, 0.0f, 0.0f),
	  rotation_(Matrix4::identity()) {}

Transform::~Transform() = default;

void Transform::translate(float x, float y, float z) {
		position.x += x;
		position.y += y;
		position.z += z;
};

void Transform::rotate(float x, float y, float z) {
	rotation_ = rotation_
		* Matrix4::rotationX(x)
		* Matrix4::rotationY(y)
		* Matrix4::rotationZ(z);
};

Matrix4 Transform::getModelMatrix() const {
	Matrix4 translationMatrix = Matrix4::translation(position.x, position.y, position.z);
	return translationMatrix * rotation_;
}
