#ifndef BODY_H
#define BODY_H

#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture_loader.h"
#include "shader_setup.h"

#include "VertexArrays.h"

class Body {
	GLuint bodyVAO;
	GLuint bodyVertexPositionVBO;
	GLuint bodyTexCoordVBO;

public:
	Body();
	void render(void);
};

#endif //BODY_H