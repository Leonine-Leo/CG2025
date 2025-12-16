#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include "texture.h"
#include "camera.h"
#include "ModelViewerCamera.h"
#include "shader.h"
#include "window.h"
#include "object.h"
#include "FlyThroughCamera.h"


//Define the file paths
const char* vertexShaderSource = "cw3.vert";
const char* fragmentShaderSource = "cw3.frag";
const char* coneTextureFile = "c1.bmp";
const char* torusTextureFile = "t.bmp";
const char* frontSphereTextureFile = "fb.bmp";
const char* backSphereTextureFile = "bb.bmp";

//light properties
glm::vec3 lightPos = glm::vec3(2.f, 6.f, 7.f);
glm::vec3 lightDirection = glm::vec3(0.1f, -.81f, .61f);
int lightType = 4; // 1: Directional, 2: Positional, 3: Spot， 4: No Light

//camera properties
SCamera Camera;

//cone properties
glm::mat4 coneModel = glm::mat4(1.0f);
glm::vec3 coneTranslate = glm::vec3(0.f, 0.f, 0.f);
glm::vec3 defaultConeTranslate = glm::vec3(0.f, 0.f, 0.f);

//torus properties
glm::mat4 torusModel = glm::mat4(1.0f);
glm::vec3 torusTranslate = glm::vec3(0.f, -0.5f, 3.5f);
glm::vec3 defaultTorusTranslate = glm::vec3(0.f, -0.5f, 3.5f);

//sphere1 properties
glm::mat4 sphere1Model = glm::mat4(1.0f);
glm::vec3 sphere1Translate = glm::vec3(0.5f, -.35f, 1.4f);
glm::vec3 defaultSphere1Translate = glm::vec3(0.5f, -.35f, 1.4f);

//sphere2 properties
glm::mat4 sphere2Model = glm::mat4(1.0f);
glm::vec3 sphere2Translate = glm::vec3(-1.1f, 4.5f, 0.0f);
glm::vec3 defaultSphere2Translate = glm::vec3(-1.1f, 4.5f, 0.0f);

//press 1,2,3,4 to select object, and use j,k,l,i to move the object
int selectedObject = 0; // 1: cone, 2: torus, 3: front sphere, 4: back sphere


//press R to reset camera and object positions to initial values
void resetTranslates() {
	coneTranslate = defaultConeTranslate;
	torusTranslate = defaultTorusTranslate;
	sphere1Translate = defaultSphere1Translate;
	sphere2Translate = defaultSphere2Translate;
}

//mouse is used in FlyThroughCamera
bool firstMouse = true;
float prevMouseX;
float prevMouseY;
void processMouse(GLFWwindow* window, double x, double y)
{
	if (firstMouse)
	{
		prevMouseX = x;
		prevMouseY = y;
		firstMouse = false;
	}

	float dX = x - prevMouseX;
	float dY = y - prevMouseY;

	prevMouseX = x;
	prevMouseY = y;

	OrientCamera(Camera, dX, dY);
}

//
void processKeyboard(GLFWwindow* window)
{
	glfwPollEvents();
	// close window
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	// light control： Z: directional light, X: positional light, C: spot light, V: no light
	if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS){
		lightDirection = Camera.Front;
		lightType = 1;
	}

	if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
	{
		lightPos = Camera.Position;
		lightType = 2;
	}

	if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
	{
		lightDirection = Camera.Front;
		lightPos = Camera.Position;
		lightType = 3;
	}

	if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS)
	{
		lightType = 4;
	}

	// print camera position, front, up, right, worldUp, yaw, pitch, and cam_dist
	if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) {
		std::cout << "camera: position " << Camera.Position.x << " " << Camera.Position.y << " " << Camera.Position.z << std::endl;
		std::cout << "camera: front " << Camera.Front.x << " " << Camera.Front.y << " " << Camera.Front.z << std::endl;
		std::cout << "camera: up " << Camera.Up.x << " " << Camera.Up.y << " " << Camera.Up.z << std::endl;
		std::cout << "camera: right " << Camera.Right.x << " " << Camera.Right.y << " " << Camera.Right.z << std::endl;
		std::cout << "camera: worldUp " << Camera.WorldUp.x << " " << Camera.WorldUp.y << " " << Camera.WorldUp.z << std::endl;
		std::cout << "camera: yaw " << Camera.Yaw << std::endl;
		std::cout << "camera: pitch " << Camera.Pitch << std::endl;
		std::cout << "cam_dist: " << cam_dist << std::endl;

	}
	// reset camera and object positions to initial values
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
		resetCamera(Camera);
		resetTranslates();
	}

	// model viewer camera movement: up, down, left, right
	bool cam_changed = false;
	float x = 0.f, y = 0.f;
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
	{
		x = 0.f;
		y = -1.f;
		cam_changed = true;
	}
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
	{
		x = 0.f;
		y = 1.f;
		cam_changed = true;
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
	{
		x = -1.f;
		y = 0.f;
		cam_changed = true;
	}
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
	{
		x = 1.f;
		y = 0.f;
		cam_changed = true;
	}
	if (cam_changed)
	{
		MoveAndOrientCamera(Camera, glm::vec3(0, 0, 0), cam_dist, x, y);
	}

	// fly through camera movement: W: forward, S: backward, A: left, D: right
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)			MoveCamera(Camera, SCamera::FORWARD);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)			MoveCamera(Camera, SCamera::BACKWARD);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)			MoveCamera(Camera, SCamera::LEFT);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)			MoveCamera(Camera, SCamera::RIGHT);

	if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)			selectedObject = 0;
	if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)			selectedObject = 1;
	if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)			selectedObject = 2;
	if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)			selectedObject = 3;
	
	// Object movement
	glm::vec3 moveDirection(0.0f);
	if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)            moveDirection.x -= 0.01f;
	if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS)            moveDirection.x += 0.01f;
	if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)            moveDirection.y -= 0.01f;
	if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)            moveDirection.y += 0.01f;
	if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)            moveDirection.z -= 0.01f;
	if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS)            moveDirection.z += 0.01f;

	switch (selectedObject)
	{
	case 0:
		coneTranslate += moveDirection;
		break;
	case 1:
		torusTranslate += moveDirection;
		break;
	case 2:
		sphere1Translate += moveDirection;
		break;
	case 3:
		sphere2Translate += moveDirection;
		break;
	}

}



int main(int argc, char** argv)
{
	// create window
	GLFWwindow* window = CreateWindow123(800, 600, "Assessment 3");
	// set mouse to control fly-through camera
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, processMouse);

	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	//anti-aliasing
	int numMultiSamples;
	glGetIntegerv(GL_MAX_SAMPLES, &numMultiSamples);
	//load shader
	unsigned int shaderProgram = LoadShader(vertexShaderSource, fragmentShaderSource);
	//initialize camera
	InitCamera(Camera, 48, -59);
	//load textures
	GLuint coneTexture = setup_texture(coneTextureFile);
	GLuint torusTexture = setup_texture(torusTextureFile);
	GLuint frontSphereTexture = setup_texture(frontSphereTextureFile);
	GLuint backSphereTexture = setup_texture(backSphereTextureFile);
	//create objects
	Cone cone = createConeVertices(100, 0.36f, 1.f);
	Torus torus = createTorusVertices(2.8f, .7f, 100, 100);
	Sphere sphere1 = createSphereVertices(.3f, 36, 18);
	Sphere sphere2 = createSphereVertices(.3f, 36, 18);
	//create vertex array objects and vertex buffer objects
	unsigned int VAO[2];
	glGenVertexArrays(2, VAO);
	unsigned int VBO[2];
	glGenBuffers(2, VBO);

	// Bind and set vertex buffer for cone
	glBindVertexArray(VAO[0]);
	glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
	glBufferData(GL_ARRAY_BUFFER, cone.vertices.size() * sizeof(float), cone.vertices.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	// Bind and set vertex buffer for torus
	glBindVertexArray(VAO[1]);
	glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
	glBufferData(GL_ARRAY_BUFFER, torus.vertices.size() * sizeof(float), torus.vertices.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);
	unsigned int torusIBO;
	glGenBuffers(1, &torusIBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, torusIBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, torus.indices.size() * sizeof(unsigned int), torus.indices.data(), GL_STATIC_DRAW);

	//create vertex array objects and vertex buffer objects for the spheres
	unsigned int sphereVAO[2], sphereVBO[2], sphereEBO[2];
	glGenVertexArrays(2, sphereVAO);
	glGenBuffers(2, sphereVBO);
	glGenBuffers(2, sphereEBO);

	// Bind and set vertex buffer for the first sphere
	glBindVertexArray(sphereVAO[0]);
	glBindBuffer(GL_ARRAY_BUFFER, sphereVBO[0]);
	glBufferData(GL_ARRAY_BUFFER, sphere1.vertices.size() * sizeof(float), sphere1.vertices.data(), GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphereEBO[0]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sphere1.indices.size() * sizeof(unsigned int), sphere1.indices.data(), GL_STATIC_DRAW);
	// Set vertex attribute pointers
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	// Bind and set vertex buffer for the second sphere
	glBindVertexArray(sphereVAO[1]);
	glBindBuffer(GL_ARRAY_BUFFER, sphereVBO[1]);
	glBufferData(GL_ARRAY_BUFFER, sphere2.vertices.size() * sizeof(float), sphere2.vertices.data(), GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphereEBO[1]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sphere2.indices.size() * sizeof(unsigned int), sphere2.indices.data(), GL_STATIC_DRAW);
	// Set vertex attribute pointers
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	// Unbind the VAO
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glEnable(GL_DEPTH_TEST);
	glUseProgram(shaderProgram);



	while (!glfwWindowShouldClose(window))
	{
		// Set the bg color
		glClearColor(239.f / 255.f, 216.f / 255.f, 225.f / 255.f, 1.f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		// Set the light properties
		glUniform3f(glGetUniformLocation(shaderProgram, "lightDirection"), lightDirection.x, lightDirection.y, lightDirection.z);
		glUniform3f(glGetUniformLocation(shaderProgram, "lightPos"), lightPos.x, lightPos.y, lightPos.z);
		glUniform3f(glGetUniformLocation(shaderProgram, "lightColour"), 1.f, 1.f, 1.f);
		glUniform3f(glGetUniformLocation(shaderProgram, "camPos"), Camera.Position.x, Camera.Position.y, Camera.Position.z);
		glUniform1i(glGetUniformLocation(shaderProgram, "lightType"), lightType);


		// Set the view matrix
		glm::mat4 view = glm::mat4(1.f);
		view = glm::lookAt(Camera.Position, Camera.Position + Camera.Front, Camera.Up);
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));

		// Set the projection matrix
		glm::mat4 projection = glm::mat4(1.f);
		projection = glm::perspective(glm::radians(45.f), (float)800 / (float)600, .1f, 100.f);
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

		// Draw the cone
		glBindTexture(GL_TEXTURE_2D, coneTexture);
		glBindVertexArray(VAO[0]);
		coneModel = glm::mat4(1.0f);
		coneModel = glm::translate(coneModel, coneTranslate);
		coneModel = glm::scale(coneModel, glm::vec3(0.8f, .8f, .6f));
		coneModel = glm::rotate(coneModel, (float)glfwGetTime() / 2, glm::vec3(0.0f, 0.0f, 1.0f));
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(coneModel));
		glDrawArrays(GL_TRIANGLE_FAN, 0, cone.segment + 2);

		// Draw the torus
		glBindTexture(GL_TEXTURE_2D, torusTexture);
		glBindVertexArray(VAO[1]);
		//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, torusIBO);
		torusModel = glm::mat4(1.0f);
		torusModel = glm::scale(torusModel, glm::vec3(0.1f, .1f, .1f));
		torusModel = glm::translate(torusModel, torusTranslate);
		torusModel = glm::rotate(torusModel, (float)glfwGetTime() / 2, glm::vec3(0.0f, 0.0f, 1.0f));
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(torusModel));
		glDrawElements(GL_TRIANGLES, torus.indices.size(), GL_UNSIGNED_INT, 0);


		// Draw the front sphere
		glBindTexture(GL_TEXTURE_2D, frontSphereTexture);
		glBindVertexArray(sphereVAO[0]);
		sphere1Model = glm::mat4(1.0f);
		sphere1Model = glm::scale(sphere1Model, glm::vec3(0.35f, 0.35f, 0.35f));
		sphere1Model = glm::translate(sphere1Model, sphere1Translate);
		sphere1Model = glm::rotate(sphere1Model, (float)glfwGetTime() / 2, glm::vec3(0.0f, 0.0f, 1.0f));
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(sphere1Model));
		glDrawElements(GL_TRIANGLES, sphere1.indices.size(), GL_UNSIGNED_INT, 0);

		// Draw the back sphere
		glBindTexture(GL_TEXTURE_2D, backSphereTexture);
		glBindVertexArray(sphereVAO[1]);
		sphere2Model = glm::mat4(1.0f);
		sphere2Model = glm::scale(sphere2Model, glm::vec3(0.5f, 0.5f, 0.5f));
		sphere2Model = glm::translate(sphere2Model, sphere2Translate);
		sphere2Model = glm::rotate(sphere2Model, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(sphere2Model));
		glDrawElements(GL_TRIANGLES, sphere2.indices.size(), GL_UNSIGNED_INT, 0);

		glBindVertexArray(0);
		glfwSwapBuffers(window);
		processKeyboard(window);
	}

	glfwTerminate();

	return 0;
}

