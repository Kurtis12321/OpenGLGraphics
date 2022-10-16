#include "main.h"

int main(int argc, char* argv[])
{
    init(argc, argv);
    glutMainLoop();
    return 0;
}

void init(int argc, char* argv[])
{
    glutInit(&argc, argv);

    glutInitContextVersion(4, 3);
    glutInitContextProfile(GLUT_COMPATIBILITY_PROFILE);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(800, 800);
    glutInitWindowPosition(64, 64);
    glutCreateWindow("OpenGL Window");

    glutDisplayFunc(display);

    GLenum err = glewInit();

    if (err == GLEW_OK)
    {
        std::cout << "GLEW initialised okay\n";
    }
    else
    {
        std::cout << "GLEW could not be initialised!\n";
        throw;
    }

    glClearColor(0.0, 0.0, 0.0, 0.0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //drawRainbowTriangle();
    drawShapes();
    
    glutSwapBuffers();
}

void drawRainbowTriangle()
{
    glBegin(GL_TRIANGLES);
    
    glEnable(GL_BLEND);
    glShadeModel(GL_SMOOTH);

    glColor3f(255, 0, 0);
    glVertex2f(0.0, 0.0);
    
    glColor3f(0, 255, 0);
    glVertex2f(0.0, 1.0);

    glColor3f(0, 0, 255);
    glVertex2f(1.0, 0.0);
    
    glEnd();
}

void drawShapes()
{

    drawColouredSquare(255.0f,0.0f,0.0f,-0.8f,0.4f);
    drawColouredSquare(0.0f,255.0f,0.0f,-0.6f,-0.2f);
    drawGradientSquare(255.0f, 255.0f, 255.0f,0.0f, 0.0f, 0.0f, -0.9f, -0.5f, 0.4f);
    drawColouredEquilateralTriangle(0.0f, 0.0f, 255.0f, 0.0f, -0.3f);
    drawGradientEquilateralTriangle(0.15f, -0.1f);
    drawColouredHexagon(255.0f, 255.0f, 0.0f, 0.2f, 0.4f);
}

void drawColouredSquare(float red, float green, float blue, float x, float y, float size)
{
    glBegin(GL_QUADS);
    
    glColor3f(red, green, blue);
    
    glVertex2f(x, y);
    glVertex2f(x + size, y);
    glVertex2f(x + size, y + size);
    glVertex2f(x, y + size);

    glEnd();
}

void drawGradientSquare(float red, float green, float blue, float red2, float green2, float blue2, float x, float y, float size)
{
    glBegin(GL_QUADS);
    glEnable(GL_BLEND);
    
    glColor3f(red, green, blue);
    glVertex2f(x, y);

    glColor3f(red2, green2, blue2);
    glVertex2f(x + size, y);

    glColor3f(red, green, blue);
    glVertex2f(x + size, y + size);

    glColor3f(red2, green2, blue2);
    glVertex2f(x, y + size);

    glDisable(GL_BLEND);
    glEnd();
}


void drawColouredEquilateralTriangle(float red, float green, float blue, float x, float y, float size)
{
    glBegin(GL_TRIANGLES);

    glColor3f(red, green, blue);

    glVertex2f(x, y);
    glVertex2f(x + size, y);
    glVertex2f(x + (size / 2), y + size);

    glEnd();
}

void drawGradientEquilateralTriangle(float x, float y, float size)
{
    glBegin(GL_TRIANGLES);
    glEnable(GL_BLEND);
    
    glColor3f(255.0f, 0.0f, 0.0f);
    glVertex2f(x, y);
    glColor3f(0.0f, 255.0f, 0.0f);
    glVertex2f(x + size, y);
    glColor3f(0.0f, 0.0f, 255.0f);
    glVertex2f(x + (size / 2), y - size);

    glDisable(GL_BLEND);
    glEnd();
}

void drawColouredRightAngledTriangle(float red, float green, float blue, float x, float y, float size)
{
    glBegin(GL_TRIANGLES);

    glColor3f(red, green, blue);

    glVertex2f(x, y);
    glVertex2f(x + size, y);
    glVertex2f(x + size, y + size);

    glEnd();
}

void drawColouredHexagon(float red, float green, float blue, float x, float y, float size)
{
    glBegin(GL_POLYGON);

    glColor3f(red, green, blue);

    glVertex2f(x, y);
    glVertex2f(x + (size / 2.0f), y);
    glVertex2f(x + (size), y + (size / 2.0f));
    glVertex2f(x + (size / 2.0f), y + size);
    glVertex2f(x, y + size);
    glVertex2f(x - (size / 2.0f), y + (size / 2.0f));

    glEnd();
}



