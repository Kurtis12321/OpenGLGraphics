#ifndef WHEEL_H
#define WHEEL_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

// declare tyre as a class to prevent include loops
class Tyre;

class Wheel
{
	GLuint wheelVAO;
	GLuint wheelVertexPositionVBO;
	GLuint wheelTexCoordVBO;
	Tyre* tyre;

public:
	Wheel();
	void render(GLuint texture, GLuint tyreTexture);
};


#endif