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

void drawRainbowTriangle(void);

void drawShapes(void);

void drawColouredSquare(float red, float green, float blue, float x=0.0f, float y=0.0f, float size=0.5f);
void drawGradientSquare(float red, float green, float blue, float red2, float green2, float blue2, float x=0.0f, float y=0.0f, float size=0.5f);
void drawColouredEquilateralTriangle(float red, float green, float blue, float x=0.0f, float y=0.0f, float size=0.5f);
void drawGradientEquilateralTriangle(float x=0.0f, float y=0.0f, float size=0.5f);
void drawColouredRightAngledTriangle(float red, float green, float blue, float x=0.0f, float y=0.0f, float size=0.5f);
void drawColouredHexagon(float red, float green, float blue, float x=0.0f, float y=0.0f, float size=0.5f);

#endif