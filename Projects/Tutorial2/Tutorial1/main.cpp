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

    glutInitWindowSize(1800, 900);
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

    //drawLines();
    //drawSquare();
    //drawTriangle();
    drawStar();
    
    glutSwapBuffers();
}

void drawLines()
{
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.5f, 0.5f);
    glVertex2f(0.8f,0.8f);
    glVertex2f(-0.5f, 0.0f);
    glEnd();
}

void drawSquare()
{
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.5f, 0.0f);
    glVertex2f(0.5f, 0.5f);
    glVertex2f(0.0f, 0.5f);
    glEnd();
}

void drawTriangle()
{
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.5f, 0.0f);
    glVertex2f(0.5f, 0.5f);
    glEnd();
}

void drawStar()
{
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.65f, 0.0f);
    glVertex2f(0.9f, 0.5f);
    glVertex2f(1.4f, 0.55f);
    glVertex2f(1.05f, 0.9f);
    glVertex2f(1.2f, 1.4f);
    glVertex2f(0.65f, 1.1f);
    glVertex2f(0.2f, 1.4f);
    glVertex2f(0.35f, 0.9f);
    glVertex2f(0.0f, 0.55f);
    glVertex2f(0.5f, 0.5f);
    glEnd();
}



