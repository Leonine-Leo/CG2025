#pragma once


struct SCamera
{
	enum Camera_Movement
	{
		FORWARD,
		BACKWARD,
		LEFT,
		RIGHT
	};

	glm::vec3 Position;
	glm::vec3 Front;
	glm::vec3 Up;
	glm::vec3 Right;

	glm::vec3 WorldUp;

	float Yaw;
	float Pitch;

	const float MovementSpeed = 0.1f;
	float MouseSensitivity = 0.1f;
	//set the initial location to present a similar view
	glm::vec3 defaultPosition = glm::vec3(0.882555f, -2.10358f, 1.52863f);
	glm::vec3 defaultFront = glm::vec3(-0.321394f, 0.766044f, -0.55667f);
	glm::vec3 defaultUp = glm::vec3(0.383022f, 0.642788f, 0.663414f);
	glm::vec3 defaultRight = glm::vec3(0.866025, 0, -0.5);
	glm::vec3 defaultWorldUp = glm::vec3(0, 1, 0);
	float defaultYaw = 60.f;
	float defaultPitch = -50.f;

};

float cam_dist = 2.74602f;

//update camera distance beform update camera position to give a better camera experience when switching between 2 types of camera
void updateCamDist(SCamera& in)
{
	cam_dist = sqrt(in.Position.x * in.Position.x + in.Position.y * in.Position.y + in.Position.z * in.Position.z);
}

//reset to he initial locaiton
void resetCamera(SCamera& in)
{
	in.Position = in.defaultPosition;
	in.Front = in.defaultFront;
	in.Up = in.defaultUp;
	in.Right = in.defaultRight;
	in.WorldUp = in.defaultWorldUp;
	in.Yaw = in.defaultYaw;
	in.Pitch = in.defaultPitch;
	updateCamDist(in);
}

void InitCamera(SCamera& in, float y, float p)
{
	resetCamera(in);
	updateCamDist(in);
}

void setDefaultCamera(SCamera& in)
{

}