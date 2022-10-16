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

    drawTriangle();

    glutSwapBuffers();
}

void drawTriangle()
{
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.0f, 0.25f);
    glVertex2f(0.25f, 0.25f);
    glVertex2f(0.25f, 0.0f);
    glEnd();
}
