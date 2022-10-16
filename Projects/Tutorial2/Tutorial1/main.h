#ifndef MAIN_H
#define MAIN_H

#include <FreeImage\FreeImagePlus.h>
#include <wincodec.h>
#include <glew\glew.h>
#include <freeglut\freeglut.h>
#include <CoreStructures\CoreStructures.h>

#include <iostream>

void init(int arc, char* argv[]);
void display(void);

void drawLines(void);
void drawSquare(void);
void drawTriangle(void);
void drawStar(void);
void drawTriangleFan(void);
void drawTriangleStrip(void);
void drawWeighingScales(void);

#endif