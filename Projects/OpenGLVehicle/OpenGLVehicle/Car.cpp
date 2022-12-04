#include "Car.h"
#include "Wheel.h"
#include "Body.h"

Car::Car()
{
	carBody = new Body();
	wheelFront = new Wheel();
	wheelRear = new Wheel();

	// Load textures
	carBodyTexture = wicLoadTexture(std::wstring(L"Resources\\Textures\\car_t.png"));
	carBodyNormalMap = wicLoadTexture(std::wstring(L"Resources\\Textures\\car_n.png"));

	carShader = setupShaders(std::string("Shaders\\basic_vertex_shader.txt"), std::string("Shaders\\basic_fragment_shader.txt"));

	locT = glGetUniformLocation(carShader, "T");
}

void Car::renderCar(float x, float y, float scale, float rotation)
{
	glUseProgram(carShader);

	glm::mat4 T = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f));
	glm::mat4 R = glm::rotate(glm::mat4(1.0f), glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f));
	glm::mat4 S = glm::scale(glm::mat4(1.0f), glm::vec3(scale, scale, 1.0f));

	glm::mat4x4 carBodyTransform = T * R * S;

	//send transform to shader
	glUniformMatrix4fv(locT, 1, GL_FALSE, (GLfloat*)&carBodyTransform); //may need to change value_ptr to a cast to (GLfloat*)

	glBindTexture(GL_TEXTURE_2D, carBodyTexture);

	//draw the car body
	carBody->render();

	glm::mat4x4 wheelFrontToBodyTransform = glm::translate(glm::mat4(1.0f), glm::vec3(0.5f, 0.5f, 0.0f));
	glm::mat4x4 wheelRearToBodyTransform = glm::translate(glm::mat4(1.0f), glm::vec3(-0.5f, -0.5f, 0.0f));

	glm::mat4x4 wheelFrontTransform = carBodyTransform * wheelFrontToBodyTransform;
	glm::mat4x4 wheelRearTransform = carBodyTransform * wheelRearToBodyTransform;

	//draw the front wheel
	glUniformMatrix4fv(locT, 1, GL_FALSE, (GLfloat*)&wheelFrontTransform); //may need to change value_ptr to a cast to (GLfloat*)
	glBindTexture(GL_TEXTURE_2D, wheelTexture);
	wheelFront->render();

	//draw the rear wheel
	glUniformMatrix4fv(locT, 1, GL_FALSE, (GLfloat*)&wheelRearTransform); //may need to change value_ptr to a cast to (GLfloat*)
	glBindTexture(GL_TEXTURE_2D, wheelTexture);
	wheelRear->render();
}
