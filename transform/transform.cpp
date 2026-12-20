#include "transform.hpp"

Transform::Transform()
	: position(0.0f, 0.0f, 0.0f),
	  rotation_(Matrix4::identity()),
	  pivot_(0.0f, 0.0f, 0.0f) {}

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

void Transform::setPivot(const Vector3 &pivot) {
	pivot_ = pivot;
}

Matrix4 Transform::getModelMatrix() const {
	Matrix4 translationMatrix = Matrix4::translation(position.x, position.y, position.z);
	Matrix4 toPivot = Matrix4::translation(pivot_.x, pivot_.y, pivot_.z);
	Matrix4 fromPivot = Matrix4::translation(-pivot_.x, -pivot_.y, -pivot_.z);
	return translationMatrix * toPivot * rotation_ * fromPivot;
}

void Transform::reset() {
	position = Vector3(0.0f, 0.0f, 0.0f);
	rotation_ = Matrix4::identity();
}
