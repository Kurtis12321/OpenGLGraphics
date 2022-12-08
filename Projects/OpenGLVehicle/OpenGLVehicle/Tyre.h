#ifndef TYRE_H
#define TYRE_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

#include "globals.h"

class Tyre
{

	GLuint tyreVAO;
	GLuint tyreVertexPositionVBO;
	GLuint tyreTexCoordVBO;
public:

	Tyre();
	void renderTyre(GLuint texture, GLuint normalMap);
};

#endif //TYRE_H