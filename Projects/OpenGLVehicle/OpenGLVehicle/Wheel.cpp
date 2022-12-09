//Adapted from the Circle class from the tutorial resources

#include "Wheel.h"
#include "tyre.h"

struct GUVector2 {	float x, y;	};

const float PI = 3.1416;
const int NUM_POINTS = 32;
const int NUM_VERTICES = NUM_POINTS + 2;

Wheel::Wheel()
{
	// Create arrays to hold vertex & texture coord data
	GUVector2* vertices = (GUVector2*)malloc(NUM_VERTICES * sizeof(GUVector2));
	GUVector2* texCoords = (GUVector2*)malloc(NUM_VERTICES * sizeof(GUVector2));

	// Store point at origin (centre of circle / triangle fan used to render the circle)
	vertices[0].x = 0.0f;
	vertices[0].y = 0.0f;

	texCoords[0].x = 0.5f;
	texCoords[0].y = 0.5f;

	// Setup points around the circumference of the circle
	float theta = 0.0f;
	float theta_delta = (PI * 2.0f) / float(NUM_POINTS);

	for (int i = 1; i < NUM_VERTICES; ++i, theta += theta_delta) {

		float x = cosf(theta);
		float y = sinf(theta);

		// Setup vertex coordinate
		vertices[i].x = x;
		vertices[i].y = y;

		// Setup corresponding texture coordinate
		texCoords[i].x = (x * 0.5f) + 0.5f;
		texCoords[i].y = 1.0f - ((y * 0.5f) + 0.5f);
	}
	
	glGenVertexArrays(1, &wheelVAO);
	glBindVertexArray(wheelVAO);
	
	glGenBuffers(1, &wheelVertexPositionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, wheelVertexPositionVBO);
	glBufferData(GL_ARRAY_BUFFER, NUM_VERTICES * sizeof(GUVector2), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray(0);
	
	glGenBuffers(1, &wheelTexCoordVBO);
	glBindBuffer(GL_ARRAY_BUFFER, wheelTexCoordVBO);
	glBufferData(GL_ARRAY_BUFFER, NUM_VERTICES * sizeof(GUVector2), texCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);

	// rmemeber to free the memory allocated for the vertices & texCoords arrays
	free(vertices);
	free(texCoords);

	tyre = new Tyre();
}


void Wheel::render(GLuint texture, GLuint tyreTexture) {

	glBindTexture(GL_TEXTURE_2D, texture);

	glBindVertexArray(wheelVAO);
	glDrawArrays(GL_TRIANGLE_FAN, 0, NUM_VERTICES);
	glBindVertexArray(0);

	glBindTexture(GL_TEXTURE_2D, 0);

	tyre->renderTyre(tyreTexture);
}
