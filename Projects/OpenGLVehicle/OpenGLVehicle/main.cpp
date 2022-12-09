#include <FreeImage\FreeImagePlus.h>
#include <wincodec.h>
#include <glew\glew.h>
#include <freeglut\freeglut.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <stack>
#include <cstdlib>

#include "texture_loader.h"
#include "shader_setup.h"

#include "VertexArrays.h"
#include "Car.h"

void init(int argc, char* argv[]);
void display(void);

void setupBackgroundQuad(void);
void drawBackgroundQuad(void);

void drawTree(glm::mat4x4& modelMatrix);
void drawTreeTrunk(void);

void keyPressed(unsigned char key, int x, int y);
void mouseMoved(int x, int y);
void mouseButtonPressed(int button, int state, int x, int y);
void animateTrees(void);

int mouseX;
int mouseY;
bool mDown = false;

// Matrix stack that is used for the tree hierarchy
std::stack<glm::mat4x4> matrixStack;
glm::mat4 modelViewMatrix = glm::mat4(1); //modelview matrix

Car* carPtr = nullptr;
float carX = 0.0f;
float carY = 0.0f;
float wheelRotation = 0.0f;

float treeLength = 1.0f;

float branchAngle1 = 0.0f;
float branchAngle2 = 0.1f;
float branchAngle3 = 0.0f;
float branchAngle1b = glm::radians(-25.0f);

GLuint BackgroundTexture; // Texture ID for background image
GLuint treeTrunkTexture; // Texture ID for tree trunk

GLuint shaderProgram_background; // Shader program ID for background

GLuint loc_uTransform; // Location of "T" uniform variable
GLuint loc_uTexture; // Location of "texture" uniform variable

GLuint backgroundQuadVAO;
GLuint backgroundQuadVertexVBO;
GLuint backgroundQuadTextureVBO;

int main(int argc, char* argv[])
{
	init(argc, argv);
	srand(static_cast<unsigned>(time(0)));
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

	// Register functions with glut
	glutDisplayFunc(display);
	glutKeyboardFunc(keyPressed);
	glutMouseFunc(mouseButtonPressed);
	glutMotionFunc(mouseMoved);
	glutIdleFunc(animateTrees);

	// 2. Initialise GLEW library
	GLenum err = glewInit();

	// Ensure the GLEW library was initialised successfully before proceeding
	if (err == GLEW_OK) 
	{
		std::cout << "GLEW initialised okay\n";
	}
	else
	{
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

	// Setup shader program
	shaderProgram_background = setupShaders(std::string("Shaders\\vertexShader.txt"), std::string("Shaders\\fragmentShader.txt"));
	loc_uTransform = glGetUniformLocation(shaderProgram_background, "u_transform");
	loc_uTexture = glGetUniformLocation(shaderProgram_background, "u_texture");

	setupBackgroundQuad();

	BackgroundTexture = fiLoadTexture("Resources\\Textures\\background.png");
	treeTrunkTexture = fiLoadTexture("Resources\\Textures\\trunk_t.png");

	// Set Projection Matrix
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-10.0f, 10.0f, -10.0f, 10.0f);

	// Set ModelView Matrix
	glMatrixMode(GL_MODELVIEW);
	glm::vec3 eye(0.0f, 0.0f, -0.5f);
	glm::vec3 target(0.0f, 0.0f, 0.0f);
	glm::vec3 up(0.0f, 1.0f, 0.0f);
	modelViewMatrix = glm::lookAt(eye, target, up);

	// Create a new instance of the car class
	carPtr = new Car();
}

void display(void)
{
	//clear the buffers to the following preset values
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	drawBackgroundQuad();
	
	glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1), 0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
	glm::mat4 translationMatrix = glm::translate(glm::mat4(1), glm::vec3(-3.5f, -1.5f, 0.0f));

	glUseProgram(0);

	// draw 2 trees
	for (int i = 0; i < 2; i++)
	{
		rotationMatrix = translationMatrix * rotationMatrix; // apply rotation and translation to the model matrix
		glLoadMatrixf(glm::value_ptr(rotationMatrix)); //specify the matrix to be used for the modelview matrix
		
		drawTree(rotationMatrix);
	}

	carPtr->render(carX, carY, 0.2f, wheelRotation); // draw the car

	//instructs the rendering that you are done with the current frame and buffers should be swapped to work on the next one.
	glutSwapBuffers();
}

// Function to configure the VAO and VBOS for the background quad
void setupBackgroundQuad(void)
{
	glGenVertexArrays(1, &backgroundQuadVAO);
	glBindVertexArray(backgroundQuadVAO);
	
	glGenBuffers(1, &backgroundQuadVertexVBO);
	glBindBuffer(GL_ARRAY_BUFFER, backgroundQuadVertexVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(g_bgQuadVerts), g_bgQuadVerts, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &backgroundQuadTextureVBO);
	glBindBuffer(GL_ARRAY_BUFFER, backgroundQuadTextureVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(g_bgQuadTexCoords), g_bgQuadTexCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

// Function that draws the background quad
void drawBackgroundQuad(void)
{
	glUseProgram(shaderProgram_background); //specify the shader program to use

	glActiveTexture(GL_TEXTURE0); //set the active texture unit
	glBindTexture(GL_TEXTURE_2D, BackgroundTexture); //bind the background texture to the texture unit
	glUniform1i(loc_uTexture, 0); //set the uniform in the shader
	glEnable(GL_TEXTURE_2D); //enable texturing
	
	glm::mat4x4 S = glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 1.0f));
	glUniformMatrix4fv(loc_uTransform, 1, GL_FALSE, glm::value_ptr(S)); //set the translation uniform in the shader
	
	glBindVertexArray(backgroundQuadVAO); //set the VAO to use
	glDrawArrays(GL_QUADS, 0, 4); //draw the quad
	
	glUseProgram(0); //disable the shader program
}

// Function to draw a tree using a matrix stack (takes in a modelViewMatrix to apply to the tree)
void drawTree(glm::mat4x4 &modelMatrix)
{
	// draw object
	// apply transforms
	// push to matrix stack
	// draw children
	// push to stack
	// revert to top of stack

	//Tree base
	matrixStack.push(modelMatrix);
	modelMatrix = modelMatrix * glm::rotate(glm::mat4(1.0f), branchAngle1, glm::vec3(0.0f, 0.0f, 1.0f));
	glLoadMatrixf(glm::value_ptr(modelMatrix));
	drawTreeTrunk();
	matrixStack.push(modelMatrix);

	//Trunk 1

	modelMatrix = modelMatrix * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, treeLength, 0.0f)) * glm::rotate(glm::mat4(1.0f), branchAngle2, glm::vec3(0.0f, 0.0f, 1.0f));
	glLoadMatrixf(glm::value_ptr(modelMatrix));
	drawTreeTrunk();
	matrixStack.push(modelMatrix);

	// Branch 1

	modelMatrix = modelMatrix * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, treeLength, 0.0f)) * glm::rotate(glm::mat4(1.0f), branchAngle3, glm::vec3(0.0f, 0.0f, 1.0f));
	glLoadMatrixf(glm::value_ptr(modelMatrix));
	drawTreeTrunk();

	// go back out to trunk 1
	modelMatrix = matrixStack.top();
	matrixStack.pop();
	matrixStack.push(modelMatrix);

	// Branch 2

	modelMatrix = modelMatrix * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, treeLength, 0.0f)) * glm::rotate(glm::mat4(1.0f), branchAngle1b, glm::vec3(0.0f, 0.0f, 1.0f));
	glLoadMatrixf(glm::value_ptr(modelMatrix));
	drawTreeTrunk();
	
	matrixStack.pop();
	matrixStack.pop();
	modelMatrix = matrixStack.top();
	matrixStack.pop(); //return to the top of the stack
}

// Function to draw a tree trunk in immediate mode
void drawTreeTrunk(void) {

	glBindTexture(GL_TEXTURE_2D, treeTrunkTexture); //bind the tree trunk texture to the texture unit
	glEnable(GL_TEXTURE_2D); //enable texturing

	glBegin(GL_TRIANGLE_STRIP);

	glTexCoord2f(0.4f, 1.0f);
	glVertex2f(-0.05f, 0.0f);

	glTexCoord2f(0.4f, 0.0f);
	glVertex2f(-0.05f, treeLength);

	glTexCoord2f(0.6f, 1.0f);
	glVertex2f(0.05f, 0.0f);

	glTexCoord2f(0.6f, 0.0f);
	glVertex2f(0.05f, treeLength);

	glEnd();

}

// Function called if a mouse button if pressed down (allows the user to move the car around the scene)
void mouseButtonPressed(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON)
	{
		if (state == GLUT_DOWN) 
		{
			mouseX = x;
			mouseY = y;
			mDown = true;
		}
		else if (state == GLUT_UP) 
		{
			mDown = false;
		}
	}
}

// Function called if the mouse is moved (allows the user to move the car around the scene)
void mouseMoved(int x, int y)
{
	if (mDown) {

		int dx = x - mouseX;
		int dy = y - mouseY;

		carX += static_cast<float>(dx) * 0.0025f;
		carY -= static_cast<float>(dy) * 0.0025f;
		
		mouseX = x;
		mouseY = y;

		glutPostRedisplay();
	}
}

// Function called when a key is pressed
void keyPressed(unsigned char key, int x, int y)
{
	if (key == 'w')// make car wheels spin
	{
		wheelRotation += 5.0f;

		glutPostRedisplay();
	}
	if (key == 's')// make car wheels spin backwards
	{
		wheelRotation -= 5.0f;

		glutPostRedisplay();
	}

	if (key == 'r') //reset the scene
	{
		branchAngle1 = 0.0f;
		branchAngle2 = 0.0f;
		branchAngle3 = 0.0f;
		branchAngle1b = glm::radians(45.0f);

		carX = 0.0f;
		carY = 0.0f;

		glutPostRedisplay();
	}
}

// Function called to animate the scene
void animateTrees(void)
{
	// generate random number between 1 and 10
	int random = rand() % 10 + 1;

	// if the angle of the trees is less than -45 or greater than 45, reset the angle
	if (branchAngle1 < glm::radians(45.0f) || branchAngle1 > glm::radians(-45.0f))
	{
		// randomly move the trees left and right
		switch (random)
		{
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
			branchAngle1 += 0.001f;
			branchAngle2 += 0.001f;
			branchAngle3 += 0.001f;
			branchAngle1b += 0.001f;
			break;
		case 6:
			break;
		default:
			branchAngle1 -= 0.001f;
			branchAngle2 -= 0.001f;
			branchAngle3 -= 0.001f;
			branchAngle1b -= 0.001f;
			break;
		}
	}
	else
	{
		branchAngle1 = 0.0f;
		branchAngle2 = 0.0f;
		branchAngle3 = 0.0f;
		branchAngle1b = glm::radians(-25.0f);
	}

	glutPostRedisplay();
}