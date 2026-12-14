#include "transform.hpp"

Transform::Transform() : position(0.0f, 0.0f, 0.0f), rotation(0.0f, 0.0f, 0.0f) {};

Transform::~Transform() = default;

void Transform::translate(float x, float y, float z) {
		position.x += x;
		position.y += y;
		position.z += z;
};

void Transform::rotate(float x, float y, float z) {
		rotation.x += x;
		rotation.y += y;
		rotation.z += z;
};

Matrix4 Transform::getModelMatrix() const {
		Matrix4 translationMatrix = Matrix4::translation(position.x, position.y, position.z);
		Matrix4 rotationXMatrix = Matrix4::rotationX(rotation.x);
		Matrix4 rotationYMatrix = Matrix4::rotationY(rotation.y);
		Matrix4 rotationZMatrix = Matrix4::rotationZ(rotation.z);

		return translationMatrix * rotationZMatrix * rotationYMatrix * rotationXMatrix;
}
