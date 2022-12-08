#ifndef BODY_H
#define BODY_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

#include "globals.h"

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
	0.084f, 0.068f,
	0.084f, 0.076f,
	0.017f, 0.1521f,
	0.015f, 0.244f,
	0.023f, 0.2776f,
	0.023f, 0.289f,
	0.126f, 0.3166f,
	0.067f, 0.369f,
	0.1f,	0.529f,
	0.34f,	0.712f,
	0.44f,	0.989f,
	0.58f,	0.989f,
	0.69f,	0.928f,
	0.87f,	0.649f,
	0.97f,	0.529f,
	0.98f,	0.327f,
	0.99f,	0.289f,
	0.99f,	0.277f,
	0.98f,	0.24f,
	0.96f,	0.251f,
	0.94f,	0.164f,
	0.85f,	0.084f,
	0.68f,	0.012f,
	0.26f,	0.012f
};

class Body {
	GLuint bodyVAO;
	GLuint bodyVertexPositionVBO;
	GLuint bodyTexCoordVBO;

public:
	Body();
	void render(void);
};

#endif //BODY_H