#include "Body.h"

Body::Body()
{
	glGenVertexArrays(1, &bodyVAO);
	glBindVertexArray(bodyVAO);

	glGenBuffers(1, &bodyVertexPositionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, bodyVertexPositionVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(g_bodyVertices), g_bodyVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &bodyTexCoordVBO);
	glBindBuffer(GL_ARRAY_BUFFER, bodyTexCoordVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(g_bodyTexCoords), g_bodyTexCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

void Body::render(void)
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glBindVertexArray(bodyVAO);
	glDrawArrays(GL_POLYGON, 0, 24);
	glBindVertexArray(0);

	glDisable(GL_BLEND);
}