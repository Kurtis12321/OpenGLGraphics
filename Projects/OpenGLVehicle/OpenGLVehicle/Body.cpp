#include "Body.h"

Body::Body()
{
	glGenVertexArrays(1, &bodyVAO);
	glBindVertexArray(bodyVAO);

	glGenBuffers(1, &vertexPositionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, vertexPositionVBO);
	glBufferData(GL_ARRAY_BUFFER, 40, g_bodyVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);

	glGenBuffers(1, &texCoordVBO);
	glBindBuffer(GL_ARRAY_BUFFER, texCoordVBO);
	glBufferData(GL_ARRAY_BUFFER, 40, g_bodyTexCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);

	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);

	// free buffers from memory - they are no longer needed after VBOs setup
	// Commented out because it causes a crash --------------------------------------
	//free(g_bodyVertices);
	//free(g_bodyTexCoords);
}

void Body::render(void)
{
	glBindVertexArray(bodyVAO);
	glDrawArrays(GL_POLYGON, 0, 24);
}