#include "SkyBox.h"
#include <glut.h>  // Ensure you include FreeGLUT properly
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

void SkyBox::loadSkyBox(const char* front, const char* back, const char* left, const char* right, const char* up, const char* down) {
    SKYFRONT.loadTexture(front);
    SKYBACK.loadTexture(back);
    SKYLEFT.loadTexture(left);
    SKYRIGHT.loadTexture(right);
    SKYUP.loadTexture(up);
    SKYDOWN.loadTexture(down);
}

void SkyBox::drawEnvironment(float x, float y, float z,
    float length, float width, float height)
{
    // Calculate the center of the skybox
    x -= width / 2;
    y -= height / 2;
    z -= length / 2;

    glPushMatrix();
    glPushAttrib(GL_CURRENT_BIT);

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0, 1.0, 1.0);

    // Check if GL_CLAMP_TO_EDGE is available, otherwise use GL_CLAMP
    GLenum clampMode = GL_CLAMP;
#ifdef GL_CLAMP_TO_EDGE
    clampMode = GL_CLAMP_TO_EDGE;
#endif

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, clampMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, clampMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Draw the front face
    SKYFRONT.Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + width, y, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + width, y + height, z);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + height, z);
    glEnd();

    // Draw the back face
    SKYBACK.Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0); glVertex3f(x + width, y, z + length);
    glTexCoord2f(1.0, 0.0); glVertex3f(x, y, z + length);
    glTexCoord2f(1.0, 1.0); glVertex3f(x, y + height, z + length);
    glTexCoord2f(0.0, 1.0); glVertex3f(x + width, y + height, z + length);
    glEnd();

    // Draw the left face
    SKYLEFT.Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z + length);
    glTexCoord2f(1.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x, y + height, z);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + height, z + length);
    glEnd();

    // Draw the right face
    SKYRIGHT.Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0); glVertex3f(x + width, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + width, y, z + length);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + width, y + height, z + length);
    glTexCoord2f(0.0, 1.0); glVertex3f(x + width, y + height, z);
    glEnd();

    // Draw the top face
    SKYUP.Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y + height, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + width, y + height, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + width, y + height, z + length);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + height, z + length);
    glEnd();

    // Draw the bottom face
    SKYDOWN.Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0); glVertex3f(x + width, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x, y, z + length);
    glTexCoord2f(0.0, 1.0); glVertex3f(x + width, y, z + length);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glPopAttrib();
    glPopMatrix();
}
