#pragma once
#include "Vector3.h"
class Camera
{
public:
	Camera();

	void Update();

	float Yaw, Pitch, Roll;

	float speed = 10;
	float rotationSpeed = 50;
	float sensitivity = 0.1f;
	void moveForward(float deltaTime);
	void moveBackward(float deltaTime);
	void moveRight(float deltaTime);
	void moveLeft(float deltaTime);

	void rotateLeft(float deltaTime);
	void rotateRight(float deltaTime);
	void rotateUp(float deltaTime);
	void rotateDown(float deltaTime);
	void mouseRotateXY(float mouseX, float mouseY, float screenWidth, float screenHeight);
private:
	Vector3 forward, up, right;
	Vector3 position;
	Vector3 lookAt;

public:

	Vector3 getForward();
	Vector3 getUp();
	Vector3 getPosition();
	Vector3 getLookAt();
	float getSensitivity();

	void setPosition(float x, float y, float z);
	void setPosition(Vector3 position);
	void setLookAt(float x, float y, float z);
	void setLookAt(Vector3 lookAt);
	void setSensitivity(float sensitivity);
};

