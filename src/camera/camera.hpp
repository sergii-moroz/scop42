#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "vector3.hpp"
#include "matrix4.hpp"

enum CameraMovement {
	FORWARD,
	BACKWARD,
	LEFT,
	RIGHT,
	UP,
	DOWN
};

class Camera {
	public:
		Camera();

		Matrix4 getViewMatrix() const;
		void processKeyboard(CameraMovement direction, float deltaTime);

	private:
		Vector3 position_;
		const Vector3 front_;
		const Vector3 right_;
		const Vector3 up_;
		const float movementSpeed_;
};

#endif
