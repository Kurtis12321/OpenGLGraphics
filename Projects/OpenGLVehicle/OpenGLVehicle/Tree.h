#ifndef TREE_H
#define TREE_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

static GLfloat treeVertices[] = 
{
	0.05f,	0.0f,
	0.05f,	0.4f,
	0.05f,	0.0f,
	0.05f,	0.4f
	/*
	-1.0f, 0.0f,
	-1.0f, 2.0f,
	1.0f, 0.0f,
	1.0f, 2.0f*/
};

static GLfloat treeTexCoords[] = 
{
	0.0f, 0.0f,
	0.0f, 1.0f,
	1.0f, 1.0f,
	1.0f, 0.0f
};

class Tree
{
	GLuint trunkTexture = 0;
	GLuint treeShader = 0;
	GLuint locT = 0;

	GLuint treeVAO;
	GLuint treeVertexPositionVBO;
	GLuint treeTexCoordVBO;

public:

	glm::mat4x4 pos;

	Tree();
	void render(glm::mat4x4 transform);
};

#endif //TREE_H