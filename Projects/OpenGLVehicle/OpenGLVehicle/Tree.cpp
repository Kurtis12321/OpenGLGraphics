#include "Tree.h"

#include <iostream>

Tree::Tree()
{
	trunkTexture = wicLoadTexture(std::wstring(L"Resources\\Textures\\trunk_t.png"));

	treeShader = setupShaders(std::string("Shaders\\basic_vertex_shader.txt"), std::string("Shaders\\basic_fragment_shader.txt"));

	locT = glGetUniformLocation(treeShader, "T");

	glGenVertexArrays(1, &treeVAO);
	glBindVertexArray(treeVAO);

	// Copy vertex position data to VBO
	glGenBuffers(1, &treeVertexPositionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, treeVertexPositionVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(treeVertices), treeVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(0);

	// Copy texture coordinate data to VBO
	glGenBuffers(1, &treeTexCoordVBO);
	glBindBuffer(GL_ARRAY_BUFFER, treeTexCoordVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(treeTexCoords), treeTexCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)0);
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}

void Tree::render(glm::mat4x4 transform)
{
	glUseProgram(0);
	
	glm::mat4 T = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	glm::mat4 R = glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	glm::mat4 S = glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 1.0f));
	
	glm::mat4x4 M = T * R * S;

	glUniformMatrix4fv(locT, 1, GL_FALSE, glm::value_ptr(transform));

	glBindTexture(GL_TEXTURE_2D, trunkTexture);
	glBindVertexArray(treeVAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

