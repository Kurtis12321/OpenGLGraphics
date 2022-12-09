#include "Tyre.h"

// struct to hold vertex & texture coord data
struct Vec2{ float x, y; };

const float PI = 3.1416;
const int NUM_POINTS = 32;

// size = 2 * number of points because we need to do the inner & outer circle
const int SIZE_ARRAY = (NUM_POINTS * 2) + 10; // plus 10 to complete the circle?


Tyre::Tyre()
{
	//Create arrays to hold vertex & texture coord data
	Vec2* vertices = (Vec2*)malloc(SIZE_ARRAY * sizeof(Vec2));
	Vec2* texCoords = (Vec2*)malloc(SIZE_ARRAY * sizeof(Vec2));

	float mAngle = 0.0f;
	float outRadius = 1.35f;
	float inRadius = outRadius - 0.35f;
	float angleStep = 180 / NUM_POINTS;

	// create a circle from two differeing sized triangles
	for (int i = 0; i <= (SIZE_ARRAY - 1); i++)
	{
		float posX = cos(glm::radians(mAngle)) * outRadius;
		float posY = sin(glm::radians(mAngle)) * outRadius;
		mAngle += angleStep;
		vertices[i].x = posX;
		vertices[i].y = posY;

		texCoords[i].x = (posX * 0.5f) * 0.5f;
		texCoords[i].y = -(posY * 0.5f) * 0.5f;

		posX = cos(glm::radians(mAngle)) * inRadius;
		posY = sin(glm::radians(mAngle)) * inRadius;
		vertices[i + 1].x = posX;
		vertices[i + 1].y = posY;

		texCoords[i + 1].x = (posX * 0.5f) * 0.5f;
		texCoords[i + 1].y = -(posY * 0.5f) * 0.5f;

		mAngle += angleStep;
		i++;
	}

	glGenVertexArrays(1, &tyreVAO);
	glBindVertexArray(tyreVAO);
	
	glGenBuffers(1, &tyreVertexPositionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, tyreVertexPositionVBO);
	glBufferData(GL_ARRAY_BUFFER, SIZE_ARRAY * sizeof(Vec2), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(0);
	
	glGenBuffers(1, &tyreTexCoordVBO);
	glBindBuffer(GL_ARRAY_BUFFER, tyreTexCoordVBO);
	glBufferData(GL_ARRAY_BUFFER, SIZE_ARRAY * sizeof(Vec2), texCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

void Tyre::renderTyre(GLuint texture)
{
	glBindTexture(GL_TEXTURE_2D, texture);

	glBindVertexArray(tyreVAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, SIZE_ARRAY);
	glBindVertexArray(0);
}

