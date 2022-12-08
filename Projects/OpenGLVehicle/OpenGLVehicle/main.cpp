#include <FreeImage\FreeImagePlus.h>
#include <wincodec.h>
#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <iostream>

#include "texture_loader.h"
#include "shader_setup.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stack>

#include "Car.h"


/////////////
///
///	TODO:
///
///	add additional vertex points to the car body to make the texture look better
///	fix tyre texture / remove tyre texture and use colour instead
///	create a matrix stack hierarchy object
/// animation / interaction elements
///
/// cleanup code
///
///	comment code
///
///


using namespace std;

// Function prototypes
void init(int argc, char* argv[]);
void display(void);
void setupBackgroundQuad(void);
void drawBackgroundQuad(void);

// Global variables
Car* carPtr = nullptr;
float carX = 0.0f;
float carY = 0.0f;
float carRotation = 0.0f;

GLuint BackgroundTexture = 0; // Texture ID for background image
GLuint myShaderProgram; // Shader program ID
GLuint locT; // Location of "T" uniform variable

//
// Demo model
//
float theta0 = 0.0f;
float theta1 = 0.1f;
float theta2 = 0.0f;
float theta1b = glm::radians(45.0f);

// Matrix stack
stack<glm::mat4x4> matrixStack;

// Mouse input (rotation) example
void mouseButtonDown(int button_id, int state, int x, int y);
void mouseMove(int x, int y);
void keyDown(unsigned char key, int x, int y);

// Variable we'll use to animate (rotate) our star object
float theta = 0.0f;

// Variables needed to track where the mouse pointer is so we can determine which direction it's moving in
int mouse_x;
int mouse_y;
bool mDown = false;

glm::mat4 model_view = glm::mat4(1);

GLuint quadVao;
GLuint backgroundQuadVAO;
GLuint backgroundQuadVBO;
GLuint backgroundQuadTextureVBO;

static GLfloat bgQuadVerts[] =
{
	-10.0f,	-10.0f,
	10.0f,	-10.0f,
	10.0f,	10.0f,
	-10.0f,	10.0f
};

static GLfloat bgQuadTexCoords[] =
{
	1.0f,	1.0f,
	0.0f,	1.0f,
	0.0f,	0.0f,
	1.0f,	0.0f
};

GLuint quadPosVBO, quadColourVBO, quadTexCoordVBO, quadIndicesVBO;

static GLfloat boxVertices[] = {

	-0.4f, -0.7f,
	-0.4f, 0.7f,
	0.4f, -0.7f,
	0.4f, 0.7f

};
static GLubyte boxColors[] = {

	255, 0, 0,
	255, 255, 0,
	0, 255, 0,
	0, 255, 255
};

static GLfloat boxTextureCoords[] = {

0.0f, 1.0f,
0.0f, 0.0f,
1.0f, 1.0f,
1.0f, 0.0f
};

static GLubyte boxIndices[] = { 0,1,2,3 };

int main(int argc, char* argv[])
{
	init(argc, argv);
	glutMainLoop();
	return 0;
}


void init(int argc, char* argv[])
{
	// 1. Initialise FreeGLUT
	glutInit(&argc, argv);

	glutInitContextVersion(4, 3);
	glutInitContextProfile(GLUT_COMPATIBILITY_PROFILE);
	glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);

	glutInitWindowSize(800, 800);
	glutInitWindowPosition(64, 64);
	glutCreateWindow("30036965 | OpenGL Vehicle");

	// Display callback
	glutDisplayFunc(display);

	// Register keyboard and mouse callback functions
	glutKeyboardFunc(keyDown);
	glutMouseFunc(mouseButtonDown);
	glutMotionFunc(mouseMove);

	// 2. Initialise GLEW library
	GLenum err = glewInit();

	// Ensure the GLEW library was initialised successfully before proceeding
	if (err == GLEW_OK) 
	{
		cout << "GLEW initialised okay\n";
	}
	else
	{
		cout << "GLEW could not be initialised!\n";
		throw;
	}

	// Example query OpenGL state (get version number)
	int majorVersion, minorVersion;

	glGetIntegerv(GL_MAJOR_VERSION, &majorVersion);
	glGetIntegerv(GL_MINOR_VERSION, &minorVersion);

	cout << "OpenGL version " << majorVersion << "." << minorVersion << "\n\n";

	// Report maximum number of vertex attributes
	GLint numAttributeSlots;
	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &numAttributeSlots);
	cout << "GL_MAX_VERTEX_ATTRIBS = " << numAttributeSlots << endl;

	// 3. Initialise OpenGL settings and objects we'll use in our scene
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

	// Shader setup - more on this next week!!!
	myShaderProgram = setupShaders(string("Shaders\\basic_vertex_shader.txt"), string("Shaders\\basic_fragment_shader.txt"));
	locT = glGetUniformLocation(myShaderProgram, "T");

	setupBackgroundQuad();

	BackgroundTexture = fiLoadTexture("Resources\\Textures\\background.png");

	// Set Projection Matrix
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-10.0f, 10.0f, -10.0f, 10.0f);

	glMatrixMode(GL_MODELVIEW);
	glm::vec3 eye(0, 0, -0.5);
	glm::vec3 target(0, 0, 0);
	glm::vec3 up(0, 1, 0);
	model_view = glm::lookAt(eye, target, up);
	

	// Create a new instance of the car class
	carPtr = new Car();
}

void display(void)
{
	//clear the buffers to the following preset values
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	drawBackgroundQuad();
	carPtr->render(carX, carY, 0.2f, carRotation);

	//instructs the rendering that you are done with the current frame and buffers should be swapped to work on the next one.
	glutSwapBuffers();
}

void setupBackgroundQuad(void)
{
	glGenVertexArrays(1, &backgroundQuadVAO);
	glBindVertexArray(backgroundQuadVAO);

	glGenBuffers(1, &backgroundQuadVBO);
	glBindBuffer(GL_ARRAY_BUFFER, backgroundQuadVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(bgQuadVerts), bgQuadVerts, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &backgroundQuadTextureVBO);
	glBindBuffer(GL_ARRAY_BUFFER, backgroundQuadTextureVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(bgQuadTexCoords), bgQuadTexCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}


void drawBackgroundQuad(void)
{
	glUseProgram(myShaderProgram);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, BackgroundTexture);
	glUniform1i(glGetUniformLocation(myShaderProgram, "BackgroundTexture"), 0);

	//glm::mat4 T = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	//glm::mat4 R = glm::rotate(glm::mat4(1.0f), 0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
	glm::mat4 S = glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 1.0f));
	glm::mat4x4 M = S;//T * R * S;


	glUniformMatrix4fv(locT, 1, GL_FALSE, glm::value_ptr(M));
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

	//glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 800, 800, 0, GL_RGBA, GL_UNSIGNED_BYTE, &BackgroundTexture);

	std::cout << "Texture ID: " << BackgroundTexture << std::endl;
	glBindVertexArray(backgroundQuadVAO);
	glDrawArrays(GL_QUADS, 0, 4);
	
	glUseProgram(0);

	//glBindTexture(GL_TEXTURE_2D, BackgroundTexture);
	
	/*glBegin(GL_QUADS);

	glColor3ub(255, 255, 255);

	glTexCoord2f(1.0f, 1.0f);
	glVertex2f(-10.0f, -10.0f);

	glTexCoord2f(0.0f, 1.0f);
	glVertex2f(10.0f, -10.0f);

	glTexCoord2f(0.0f, 0.0f);
	glVertex2f(10.0f, 10.0f);

	glTexCoord2f(1.0f, 0.0f);
	glVertex2f(-10.0f, 10.0f);

	glEnd();*/
}

#pragma region Event handling functions

void mouseButtonDown(int button_id, int state, int x, int y) {

	if (button_id == GLUT_LEFT_BUTTON) {

		if (state == GLUT_DOWN) {

			mouse_x = x;
			mouse_y = y;

			mDown = true;

		}
		else if (state == GLUT_UP) {

			mDown = false;
		}
	}
}
void mouseMove(int x, int y) {

	if (mDown) {

		int dx = x - mouse_x;
		int dy = y - mouse_y;

		// Ctrl click to rotate, click on its own to move...
		if (glutGetModifiers() == GLUT_ACTIVE_CTRL) {


			theta1 += float(dy) * 0.01;
			theta1b += float(dy) * 0.01;
			theta2 += float(dy) * 0.01;

			carRotation += float(dy);
		}
		else {

			carX += float(dx) * 0.0025f;
			carY -= float(dy) * 0.0025f;
		}


		mouse_x = x;
		mouse_y = y;

		glutPostRedisplay();
	}
}


void keyDown(unsigned char key, int x, int y) {
	
	if (key == 'r') {

		carX = 0.0f;
		carY = 0.0f;
		carRotation = 0.0f;

		glutPostRedisplay();
	}
}

