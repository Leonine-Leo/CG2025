#pragma once

#include <glm/glm/glm.hpp>
#include "camera.h"
//same as the lab
void MoveCamera(SCamera& in, SCamera::Camera_Movement direction) {
    updateCamDist(in);
    if (direction == SCamera::FORWARD) {
        in.Position += in.Front * in.MovementSpeed;
        cam_dist -= in.MovementSpeed;
    }
    if (direction == SCamera::BACKWARD) {
        in.Position -= in.Front * in.MovementSpeed;
        cam_dist += in.MovementSpeed;
    }
    if (direction == SCamera::LEFT) in.Position -= in.Right * in.MovementSpeed;
    if (direction == SCamera::RIGHT) in.Position += in.Right * in.MovementSpeed;
}

void OrientCamera(SCamera& in, float xoffset, float yoffset)
{
    updateCamDist(in);
    in.Yaw -= xoffset * in.MouseSensitivity * 0.05;
    in.Pitch += yoffset * in.MouseSensitivity * 0.05;

    if (in.Pitch > 89.0f) in.Pitch = 89.0f;
    if (in.Pitch < -89.0f) in.Pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch)) * cam_dist;
    front.y = sin(glm::radians(in.Pitch)) * cam_dist;
    front.z = sin(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch)) * cam_dist;

    in.Front = glm::normalize(-front);
    in.Right = glm::normalize(glm::cross(in.Front, in.WorldUp));
    in.Up = glm::normalize(glm::cross(in.Right, in.Front));

}
