#ifndef CAMERA_H
#define CAMERA_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
public:
	enum class MoveDirection { Forward, Backward, Left, Right, Up, Down };

	// Constructs a Camera. Optionally pass initial mouse center coordinates (centerX, centerY).
	// If not provided, m_lastX/m_lastY will be set on first mouse callback.
	Camera(const glm::vec3& cameraPos, const glm::vec3& cameraFront, const glm::vec3& cameraUp, float centerX = 0.0f, float centerY = 0.0f);

	// Scroll zoom (yOffset is typically scroll wheel delta). Uses configurable m_zoomSpeed.
	void Scroll(double yOffset);
	void MoveMouse(double xPos, double yPos);
	void Move(MoveDirection direction, float deltaTime);

	void UpdateMouseSensitivity(float newSensitivity);

	glm::mat4 GetViewMatrix() const;
	glm::vec3 GetFront() const; // renamed from GetFrontMatrix
	glm::vec3 GetPosition() const;

	void SetPosition(const glm::vec3& pos);
	void SetMoveSpeed(float speed);

	glm::vec2 GetYawPitch() const; // returns (yaw, pitch)
	float GetFov() const;
private:
	void UpdateFront(float frontX, float frontY, float frontZ);

	// Camera attributes
	glm::vec3 m_Pos;
	glm::vec3 m_Front;
	glm::vec3 m_WorldUp;
	float m_sensitivity;

	// mouse state
	bool m_FirstMouse = true;
	float yaw = 0.0f, pitch = 0.0f; // degrees
	float fov = 45.0f;
	float moveSpeed = 5.0f;

	float m_lastX, m_lastY;

	// configurable zoom speed
	float m_zoomSpeed = 2.0f;

	// constants
	static constexpr float PITCH_LIMIT = 89.0f;
	static constexpr float MIN_FOV = 1.0f;
	static constexpr float MAX_FOV = 90.0f;
};

#endif