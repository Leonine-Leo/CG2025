#pragma once

#include <stdio.h>
#include <glm/glm/glm.hpp>
#include "camera.h"


//same as the lab
void MoveAndOrientCamera(SCamera& in, glm::vec3 target, float distance, float xoffset, float yoffset)
{
	updateCamDist(in);
	in.Yaw -= xoffset * in.MovementSpeed * 15.f;
	in.Pitch -= yoffset * in.MovementSpeed * 15.f;

	if (in.Pitch > 89.0f)                in.Pitch = 89.0f;
	if (in.Pitch < -89.0f)               in.Pitch = -89.0f;

	in.Position.x = cos(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch)) * distance;
	in.Position.y = sin(glm::radians(in.Pitch)) * distance;
	in.Position.z = sin(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch)) * distance;

	in.Front = glm::normalize(target - in.Position);
	in.Right = glm::normalize(glm::cross(in.Front, in.WorldUp));
	in.Up = glm::normalize(glm::cross(in.Right, in.Front));
}
