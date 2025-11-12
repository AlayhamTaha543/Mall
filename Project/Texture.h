#pragma once
#include <glut.h>
class Texture
{
public:


	GLuint textureID;

	void loadTexture(const char* filename);
	void Use();
};
