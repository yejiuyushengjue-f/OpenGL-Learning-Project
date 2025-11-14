#include "Camera.h"
#include <cmath>

Camera::Camera(const glm::vec3& cameraPos, const glm::vec3& cameraFront, const glm::vec3& cameraUp, float centerX, float centerY)
	:m_Pos(cameraPos), m_Front(glm::normalize(cameraFront)), m_WorldUp(cameraUp), m_lastX(centerX), m_lastY(centerY), m_sensitivity(0.05f)
{
	// initialize yaw/pitch based on provided front vector
	// front is assumed normalized
	pitch = glm::degrees(asin(m_Front.y));
	yaw = glm::degrees(atan2(m_Front.z, m_Front.x));

	// If center coords are zero, we will set them on first mouse movement via m_FirstMouse
	if (centerX == 0.0f && centerY == 0.0f)
		m_FirstMouse = true;
}

void Camera::Scroll(double yOffset)
{
	// Adjust fov using configurable zoom speed
	fov -= static_cast<float>(yOffset) * m_zoomSpeed;
	if (fov < MIN_FOV) fov = MIN_FOV;
	if (fov > MAX_FOV) fov = MAX_FOV;
}

void Camera::MoveMouse(double xPos, double yPos)
{
	if (m_FirstMouse)
	{
		m_lastX = xPos;
		m_lastY = yPos;
		m_FirstMouse = false;
	}

	float xOffset = xPos - m_lastX;
	float yOffset = m_lastY - yPos; // reversed since y-coordinates range from bottom to top
	m_lastX = xPos;
	m_lastY = yPos;

	xOffset *= m_sensitivity;
	yOffset *= m_sensitivity;

	yaw += xOffset;
	pitch += yOffset;

	if (pitch > PITCH_LIMIT)
		pitch = PITCH_LIMIT;
	if (pitch < -PITCH_LIMIT)
		pitch = -PITCH_LIMIT;

	// Convert degrees to radians for trigonometric functions
	float pitchRad = glm::radians(pitch);
	float yawRad = glm::radians(yaw);

	float x = cos(pitchRad) * cos(yawRad);
	float y = sin(pitchRad);
	float z = cos(pitchRad) * sin(yawRad);
	UpdateFront(x, y, z);
}

void Camera::Move(MoveDirection direction, float deltaTime)
{
	float velocity = moveSpeed * deltaTime;
	glm::vec3 right = glm::normalize(glm::cross(m_Front, m_WorldUp));
	if (direction == MoveDirection::Forward)
		m_Pos += m_Front * velocity;
	if (direction == MoveDirection::Backward)
		m_Pos -= m_Front * velocity;
	if (direction == MoveDirection::Left)
		m_Pos -= right * velocity;
	if (direction == MoveDirection::Right)
		m_Pos += right * velocity;
	// Move vertically along world up to keep view unchanged
	if (direction == MoveDirection::Up)
		m_Pos += m_WorldUp * velocity;
	if (direction == MoveDirection::Down)
		m_Pos -= m_WorldUp * velocity;
}

void Camera::UpdateMouseSensitivity(float newSensitivity)
{
	m_sensitivity = newSensitivity;
}

glm::mat4 Camera::GetViewMatrix() const
{
	glm::mat4 view = glm::mat4(1.0f);
	view = glm::lookAt(m_Pos, m_Pos + m_Front, m_WorldUp);
	return view;
}

glm::vec3 Camera::GetFront() const
{
	return m_Front;
}

glm::vec3 Camera::GetPosition() const
{
	return m_Pos;
}

void Camera::SetPosition(const glm::vec3& pos)
{
	m_Pos = pos;
}

void Camera::SetMoveSpeed(float speed)
{
	moveSpeed = speed;
}

glm::vec2 Camera::GetYawPitch() const
{
	return glm::vec2(yaw, pitch);
}

float Camera::GetFov() const
{
	return fov;
}

void Camera::UpdateFront(float frontX, float frontY, float frontZ)
{
	m_Front = glm::normalize(glm::vec3(frontX, frontY, frontZ));
}
