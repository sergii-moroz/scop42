#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <glad/glad.h>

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
		Vector3 position;
		Vector3 front;
		Vector3 up;
		Vector3 right;
		Vector3 worldUp;

		float yaw;
		float pitch;
		float movementSpeed;
		float mouseSensitivity;
		float zoom;


		Camera(); //Vector3 position, Vector3 up, float yaw, float pitch

		Matrix4 getViewMatrix() const;
		void processKeyboard(CameraMovement direction, float deltaTime);
		void processMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true);
		void processMouseScroll(float yoffset);

	private:
		void updateCameraVectors();
};

#endif
