#ifndef CAR_H
#define CAR_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

class Wheel;

class Car {

	Wheel* wheelFront;
	Wheel* wheelRear;

	// Textures for car body and wheels
	GLuint bodyTexture, wheelTexture;

	// Shader program for drawing the car
	GLuint carShader;

	// Uniform variable locations in carShader
	GLuint locT;


public:

	Car();
	void renderCar(float x, float y, float scale, float orientation);

};

#endif //CAR_H