#ifndef TYRE_H
#define TYRE_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

class Tyre
{

	GLuint tyreVAO;
	GLuint tyreVertexPositionVBO;
	GLuint tyreTexCoordVBO;
public:

	Tyre();
	void renderTyre(GLuint texture);
};

#endif //TYRE_H