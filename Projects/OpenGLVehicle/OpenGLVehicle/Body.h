#ifndef BODY_H
#define BODY_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

static GLfloat g_bodyVertices[] = {
	-3.8f,		-0.74f,
	-4.2f,		-0.73f,
	-4.48f,		-0.57f,
	-4.49f,		-0.38f,
	-4.62f,		-0.32f,
	-4.62f,		-0.28f,
	-4.53f,		-0.24f,
	-4.57f,		-0.1f,
	-4.54f,		0.21f,
	-1.4f,		0.59f,
	-0.51f,		1.15f,
	0.8f,		1.14f,
	1.8f,		1.03f,
	3.55f,		0.41f,
	4.44f,		0.22f,
	4.5f,		-0.2f,
	4.65f,		-0.28f,
	4.65f,		-0.33f,
	4.51f,		-0.39f,
	4.32f,		-0.37f,
	4.15f,		-0.56f,
	3.3f,		-0.74f,
	//3.3f,		-0.41f,
	//3.23f,		-0.22f,
	//3.04f,		-0.03f,
	//2.8f,		0.04f,
	//2.56f,		0.07f,
	//2.39f,		0.07f,
	//2.04f,		-0.04f,
	//1.86f,		-0.24f,
	//1.79f,		-0.46f,
	1.75f,		-0.88f,
	-2.13f,		-0.88f,
	//-2.37f,		-0.21f,
	//-2.51f,		-0.05f,
	//-2.81f,		0.05f,
	//-3.35f,		0.05f,
	//-3.55f,		-0.02f,
	//-3.68f,		-0.13f,
	//-3.77f,		-0.33f
};
static float g_bodyTexCoords[] = {
	0.0f, 0.0f,
	0.5f, 0.0f,
	0.0f, 0.5f,
	1.0f, 1.0f
};

class Body {

	GLuint bodyVAO;
	GLuint vertexPositionVBO;
	GLuint texCoordVBO;

public:
	Body();
	void render(void);
};

#endif //BODY_H