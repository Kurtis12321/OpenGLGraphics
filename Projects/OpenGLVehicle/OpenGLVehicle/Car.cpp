#include "Car.h"

#include "Wheel.h"
#include "Body.h"

Car::Car()
{
	// Create instances of the car parts
	carBody = new Body();
	wheelFront = new Wheel();
	wheelRear = new Wheel();
	
	// Load textures
	carBodyTexture = wicLoadTexture(std::wstring(L"Resources\\Textures\\car_t.png"));
	wheelTexture = wicLoadTexture(std::wstring(L"Resources\\Textures\\wheel_t.png"));
	tyreTexture = wicLoadTexture(std::wstring(L"Resources\\Textures\\tyre_t.png"));

	carShader = setupShaders(std::string("Shaders\\vertexShader.txt"), std::string("Shaders\\fragmentShader.txt"));

	locT = glGetUniformLocation(carShader, "u_transform");
}

void Car::render(float x, float y, float scale, float rotation)
{
	glUseProgram(carShader);

	glm::mat4 T = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f));
	glm::mat4 S = glm::scale(glm::mat4(1.0f), glm::vec3(scale, scale, 1.0f));

	glm::mat4x4 carBodyTransform = T * S;

	//send transform to shader
	glUniformMatrix4fv(locT, 1, GL_FALSE, glm::value_ptr(carBodyTransform)); //may need to change value_ptr to a cast to (GLfloat*)

	glBindTexture(GL_TEXTURE_2D, carBodyTexture);

	//draw the car body
	carBody->render();

	glm::mat4 wS = glm::scale(glm::mat4(1.0f), glm::vec3(scale * 2.5f, scale * 2.5f, 1.0f)); // wheel scale matrix
	glm::mat4 wheelRotation = glm::rotate(glm::mat4(1.0f), glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f)); //used to rotate the wheels

	//transforms used to position the wheels relative to the car body (* by the wS matrix to scale them appropriately)
	glm::mat4x4 wheelFrontToBodyTransform = glm::translate(glm::mat4(1.0f), glm::vec3(-3.1f, -0.7f, 0.0f)) * wS;
	glm::mat4x4 wheelRearToBodyTransform = glm::translate(glm::mat4(1.0f), glm::vec3(2.6f, -0.7f, 0.0f)) * wS;
	glm::mat4x4 wheelFrontTransform = carBodyTransform * wheelFrontToBodyTransform * wheelRotation;
	glm::mat4x4 wheelRearTransform = carBodyTransform * wheelRearToBodyTransform * wheelRotation;

	//draw the front wheel
	glUniformMatrix4fv(locT, 1, GL_FALSE, glm::value_ptr(wheelFrontTransform)); //may need to change value_ptr to a cast to (GLfloat*)
	wheelFront->render(wheelTexture, tyreTexture);

	//draw the rear wheel
	glUniformMatrix4fv(locT, 1, GL_FALSE, glm::value_ptr(wheelRearTransform)); //may need to change value_ptr to a cast to (GLfloat*)
	wheelRear->render(wheelTexture, tyreTexture);
}
