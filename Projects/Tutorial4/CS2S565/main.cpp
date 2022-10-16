#include <FreeImage\FreeImagePlus.h>
#include <wincodec.h>
#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <CoreStructures\CoreStructures.h>
#include <iostream>
#include "texture_loader.h"

using namespace std;
using namespace CoreStructures;


// Function prototypes
void init(int argc, char* argv[]);
void display(void);
void drawTriangle(void);
void drawTexturedQuad(void);

// Global variables
GLuint brickTexture;

int main(int argc, char* argv[]) {

	init(argc, argv);

	glutMainLoop();

	return 0;
}


void init(int argc, char* argv[]) {

	// 1. Initialise FreeGLUT
	glutInit(&argc, argv);

	glutInitContextVersion(4, 3);
	glutInitContextProfile(GLUT_COMPATIBILITY_PROFILE);
	glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);

	glutInitWindowSize(800, 800);
	glutInitWindowPosition(64, 64);
	glutCreateWindow("Draw a star!");

	// Display callback
	glutDisplayFunc(display);


	// 2. Initialise GLEW library
	GLenum err = glewInit();

	// Ensure the GLEW library was initialised successfully before proceeding
	if (err == GLEW_OK) {

		cout << "GLEW initialised okay\n";
	}
	else {

		cout << "GLEW could not be initialised!\n";
		throw;
	}


	// 3. Initialise OpenGL settings and objects we'll use in our scene
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

	brickTexture = fiLoadTexture("..\\..\\Common\\Resources\\Textures\\brickwall.png");
}


void display(void) {

	//clear the buffers to the following preset values
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//call our function to render our shape
	//drawTriangle();
	drawTexturedQuad();
	//instructs the rendering that you are done with the current frame and buffers should be swapped to work on the next one.
	glutSwapBuffers();
}
void drawTexturedQuad(void) {

	glBindTexture(GL_TEXTURE_2D, brickTexture);
	glEnable(GL_TEXTURE_2D);
	
	glBegin(GL_TRIANGLE_STRIP);
	glTexCoord2f(0.0f, 0.0f);
	glVertex2f(-0.5f, -0.5f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex2f(0.5f, -0.5f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex2f(-0.5f, 0.5f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex2f(0.5f, 0.5f);
	glEnd();
	glDisable(GL_TEXTURE_2D);
}


// DrawTriangle
void drawTriangle(void)
{
	//hint: use 
	glBegin(GL_LINE_LOOP);

	//e.g. 
	glVertex2f(0.0, 0.25f);
	glVertex2f(0.25, 0.25f);
	glVertex2f(0.25, 0.0f);
	glEnd();
}
