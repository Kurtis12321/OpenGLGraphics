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

// Function prototypes
void init(int argc, char* argv[]);
void display(void);

void drawCar(void);
void drawCarObj(void);
void drawHierarchy(void);

// Mouse input (rotation) example
void mouseButtonDown(int button_id, int state, int x, int y);
void mouseMove(int x, int y);
void keyDown(unsigned char key, int x, int y);

// Global variables
const int WINDOW_WIDTH = 1920;
const int WINDOW_HEIGHT = 1080;
const std::string WINDOW_TITLE = "OpenGL Vehicle";

// Matrix stack for hierarchical modelling
std::stack<glm::mat4> g_modelViewMatrixStack;
glm::mat4 g_modelView = glm::mat4(1);

// Car variables
Car* g_carPtr = nullptr;
float g_carX = 0.0f;
float g_carY = 0.0f;
float g_carRotation = 0.0f;
float g_carScale = 0.0f;
float g_theta = 0.0f;
float g_transX = 0.0f;
float g_transY = 0.0f;

GLuint g_carShaderProgram;
GLuint g_locT;

GLuint g_carTexture;
GLuint g_carNormalMap;
GLuint g_wheelTexture;
GLuint g_wheelNormalMap;
GLuint g_tyreTexture;
GLuint g_tyreNormalMap;

GLuint g_carPosVBO;
GLuint g_carTexVBO;
GLuint g_carIndicesVBO;
GLuint g_carVAO;

// Commented out values are for wheel arches (keeping in-case I need them)
static GLfloat g_carVertices[] = {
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
static float g_carTexCoords[] = {
	0.0f, 0.0f,
	0.5f, 0.5f,
	0.0f, 1.0f,
	1.0f, 1.0f
};
static GLubyte g_carVertexIndices[] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23
};

// Mouse input variables
int g_mouseX;
int g_mouseY;
bool g_mDown = false;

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

	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutInitWindowPosition(64, 64);
	glutCreateWindow(WINDOW_TITLE.c_str());

	// Display callback
	glutDisplayFunc(display);

		// Register keyboard and mouse callback functions
	glutKeyboardFunc(keyDown);
	glutMouseFunc(mouseButtonDown);
	glutMotionFunc(mouseMove);

	// 2. Initialise GLEW library
	GLenum err = glewInit();

	// Ensure the GLEW library was initialised successfully before proceeding
	if (err == GLEW_OK) {
		std::cout << "GLEW initialised okay\n";
	}
	else {
		std::cout << "GLEW could not be initialised!\n";
		throw;
	}

	// Example query OpenGL state (get version number)
	int majorVersion, minorVersion;

	glGetIntegerv(GL_MAJOR_VERSION, &majorVersion);
	glGetIntegerv(GL_MINOR_VERSION, &minorVersion);

	std::cout << "OpenGL version " << majorVersion << "." << minorVersion << "\n\n";

	// Report maximum number of vertex attributes
	GLint numAttributeSlots;
	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &numAttributeSlots);
	std::cout << "GL_MAX_VERTEX_ATTRIBS = " << numAttributeSlots << std::endl;

	// 3. Initialise OpenGL settings and objects we'll use in our scene
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

	/* TESTING CODE - REMOVE LATER
	glGenVertexArrays(1, &g_carVAO);
	glBindVertexArray(g_carVAO);

	glGenBuffers(1, &g_carPosVBO);
	glBindBuffer(GL_ARRAY_BUFFER, g_carPosVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(g_carVertices), g_carVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &g_carTexVBO);
	glBindBuffer(GL_ARRAY_BUFFER, g_carTexVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(g_carTexCoords), g_carTexCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(1);

	glGenBuffers(1, &g_carIndicesVBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_carIndicesVBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(g_carVertexIndices), g_carVertexIndices, GL_STATIC_DRAW);

	glBindVertexArray(0);
	// END TESTING CODE*/

	// Setup shaders
	g_carShaderProgram = setupShaders(std::string("Shaders\\basic_vertex_shader.txt"), std::string("Shaders\\basic_fragment_shader.txt"));
	g_locT = glGetUniformLocation(g_carShaderProgram, "T");

	// load the car textures
	g_carTexture = fiLoadTexture("..\\..\\Common\\Resources\\Textures\\car_t.png");
	g_carNormalMap = fiLoadTexture("..\\..\\Common\\Resources\\Textures\\car_n.png");
	g_wheelTexture = fiLoadTexture("..\\..\\Common\\Resources\\Textures\\wheel_t.png");
	g_wheelNormalMap = fiLoadTexture("..\\..\\Common\\Resources\\Textures\\wheel_n.png");
	g_tyreTexture = fiLoadTexture("..\\..\\Common\\Resources\\Textures\\tyre_t.png");
	g_tyreNormalMap = fiLoadTexture("..\\..\\Common\\Resources\\Textures\\tyre_n.png");

	// Set Projection Matrix
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-1.0f, 1.0f, -1.0f, 1.0f);

	glMatrixMode(GL_MODELVIEW);
	glm::vec3 eye(0, 0, -0.5);
	glm::vec3 target(0, 0, 0);
	glm::vec3 up(0, 1, 0);
	g_modelView = glm::lookAt(eye, target, up);

	// Create new Snowman instance
	g_carPtr = new Car();
}



void display(void) {

	//clear the buffers to the following preset values
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Apply transformation, rotation and scaling to the modelView matrix
	glm::mat4 R = glm::rotate(g_modelView, g_theta, glm::vec3(0.0f, 0.0f, 1.0f));
	glm::mat4 S = glm::scale(g_modelView, glm::vec3(0.1f + g_carScale, 0.2f + g_carScale, 1.0f));
	glm::mat4 T = glm::translate(g_modelView, glm::vec3(g_transX, g_transY, 0.0f));
	glm::mat4 C = T * R * S;
	glUniformMatrix4fv(g_locT, 1, GL_FALSE, glm::value_ptr(C)); // pass the transformation matrix to the shader

	// funciton that draws the car
	//drawCar();
	drawCarObj();
	//drawStar();

	//instructs the rendering that you are done with the current frame and buffers should be swapped to work on the next one.
	glutSwapBuffers();
}

void drawCar(void)
{
	glUseProgram(g_carShaderProgram);
	glBindVertexArray(g_carVAO);
	glDrawArrays(GL_POLYGON, 0, 24);
}

void drawCarObj(void)
{
	g_carPtr->renderCar(g_carX, g_carY, 0.25f, g_carRotation);
}

void drawHierarchy(glm::mat4x4& R)
{
	g_modelViewMatrixStack.push(R);

	R = R * glm::translate(glm::mat4x4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	glLoadMatrixf((GLfloat*)&R);

	//drawCar();

	g_modelViewMatrixStack.push(R);

	R = R * glm::translate(glm::mat4x4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	glLoadMatrixf((GLfloat*)&R);

	//drawWheel();
}

#pragma region Event handling functions

void mouseButtonDown(int button_id, int state, int x, int y) {

	if (button_id == GLUT_LEFT_BUTTON) {

		if (state == GLUT_DOWN) {

			g_mouseX = x;
			g_mouseY = y;

			g_mDown = true;

		}
		else if (state == GLUT_UP) {

			g_mDown = false;
		}
	}
}
void mouseMove(int x, int y) {

	if (g_mDown) {

		int dx = x - g_mouseX;
		int dy = y - g_mouseY;

		// Ctrl click to rotate, click on its own to move...
		if (glutGetModifiers() == GLUT_ACTIVE_CTRL) {
			
			
			//g_theta1 += float(dy) * 0.01;
			//g_theta1b += float(dy) * 0.01;
			//g_theta2 += float(dy) * 0.01;

			g_carRotation += float(dy);
		}
		else {

			g_carX += float(dx) * 0.0025f;
			g_carY -= float(dy) * 0.0025f;
		}


		g_mouseX = x;
		g_mouseY = y;

		glutPostRedisplay();
	}
}
void keyDown(unsigned char key, int x, int y) {

	if (key == 'r') {

		g_carX = 0.0f;
		g_carY = 0.0f;
		g_carRotation = 0.0f;

		glutPostRedisplay();
	}
}

