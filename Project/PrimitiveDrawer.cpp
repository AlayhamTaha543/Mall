
#include <glut.h>
#include <cmath>
#include "Point.h"
#include "PrimitiveDrawer.h"
#include <algorithm>
#include <vector>
#include "Camera.h"
struct Step {

    float y;           // Height position

    float z;           // Depth position

    float width;

    float length;

    float height;

};


// Escalator configuration

const int stepCount = 20;

std::vector<Step> steps;

float escalatorHeight = 10.0f;

float escalatorLength = 10.0f;

float stepHeight;

float stepLength;

float movementSpeed = 0.5f;
void initializeSteps() {

    for (int i = 0; i <stepCount; ++i) {

        steps[i].y = (i * stepHeight);

        steps[i].z = (i * stepLength);

        steps[i].width = 4.0f;

        steps[i].length = stepLength;

        steps[i].height = stepHeight;

    }

}
PrimitiveDrawer::PrimitiveDrawer() {

    // Initialize steps

    steps.resize(stepCount);

    stepHeight = escalatorHeight / stepCount;

    stepLength = escalatorLength / stepCount;

    initializeSteps();

}

// Draw a point at the given position.
void PrimitiveDrawer::DrawPoint(Point point) {
    glBegin(GL_POINTS);
    glVertex3f(point.x, point.y, point.z);
    glEnd();
}
// Draw a line between the given two positions.
void PrimitiveDrawer::DrawLine(Point start, Point end) {
    glBegin(GL_LINES);
    glVertex3f(start.x, start.y, start.z);
    glVertex3f(end.x, end.y, end.z);
    glEnd();
}

// Draw a triangle with the given three vertices.
void PrimitiveDrawer::DrawTriangle(Point v1, Point v2, Point v3) {
    glBegin(GL_TRIANGLES);
    glVertex3f(v1.x, v1.y, v1.z);
    glVertex3f(v2.x, v2.y, v2.z);
    glVertex3f(v3.x, v3.y, v3.z);
    glEnd();
}

// Draw a quadrilateral with the given four vertices.
void PrimitiveDrawer::DrawQuad(Point v1, Point v2, Point v3, Point v4) {
    glBegin(GL_QUADS);
    glVertex3f(v1.x, v1.y, v1.z);
    glVertex3f(v2.x, v2.y, v2.z);
    glVertex3f(v3.x, v3.y, v3.z);
    glVertex3f(v4.x, v4.y, v4.z);
    glEnd();
}
void PrimitiveDrawer::DrawPolygon(Point v1, Point v2, Point v3, Point v4, Point v5) {
    glBegin(GL_POLYGON);
    glVertex3f(v1.x, v1.y, v1.z);
    glVertex3f(v2.x, v2.y, v2.z);
    glVertex3f(v3.x, v3.y, v3.z);
    glVertex3f(v4.x, v4.y, v4.z);
    glVertex3f(v5.x, v5.y, v5.z);

    glEnd();
}
void Sphere() {
    glBegin(GL_QUADS);              // Each set of 4 vertices form a quad
    //glColor3f(1.0f, 0.0f, 0.0f); // Red
    glVertex2f(-0.5f, -0.5f);    // x, y
    glVertex2f(0.5f, -0.5f);
    glVertex2f(0.5f, 0.5f);
    glVertex2f(-0.5f, 0.5f);
    glEnd();
}

void PrimitiveDrawer::drawquarteSphere(GLfloat radius, int slices, int stacks, float firstVertex[3]) {

    float x = firstVertex[2];
    float y = firstVertex[1];
    float z = firstVertex[0];
    for (int i = stacks / 2; i <= stacks; ++i) {  // Loop over the lower half (stacks/2 to stacks)
        GLfloat theta1 = i * 3.145 / stacks;       // First latitude (theta)
        GLfloat theta2 = (i + 1) * 3.145 / stacks; // Next latitude (theta)

        glBegin(GL_TRIANGLE_STRIP);
        //glColor3ub(255, 255, 0);

        for (int j = 0; j <= slices / 2; ++j) {       // Loop over slices (longitude)
            GLfloat phi = j * 2 * 3.145 / slices;  // Longitude (phi)

            // First point on the strip
            GLfloat x1 = radius * sin(theta1) * cos(phi);
            GLfloat y1 = radius * cos(theta1);
            GLfloat z1 = radius * sin(theta1) * sin(phi);

            // Second point on the strip
            GLfloat x2 = radius * sin(theta2) * cos(phi);
            GLfloat y2 = radius * cos(theta2);
            GLfloat z2 = radius * sin(theta2) * sin(phi);
            glVertex3f(z + z1, y + y1, x + x1);  // First point of the strip
            glVertex3f(z + z2, y + y2, x + x2);  // Second point of the strip
        }
        glEnd();
    }
}

void PrimitiveDrawer::drawTexturedquarteSphere(GLfloat radius, int slices, int stacks, float firstVertex[3], Texture& texture) {
    texture.Use();
    float x = firstVertex[2];
    float y = firstVertex[1];
    float z = firstVertex[0];
    for (int i = stacks / 2; i <= stacks; ++i) {  // Loop over the lower half (stacks/2 to stacks)
        GLfloat theta1 = i * 3.145 / stacks;       // First latitude (theta)
        GLfloat theta2 = (i + 1) * 3.145 / stacks; // Next latitude (theta)

        glBegin(GL_TRIANGLE_STRIP);
        //glColor3ub(255, 255, 0);

        for (int j = 0; j <= slices / 2; ++j) {       // Loop over slices (longitude)
            GLfloat phi = j * 2 * 3.145 / slices;  // Longitude (phi)

            // First point on the strip
            GLfloat x1 = radius * sin(theta1) * cos(phi);
            GLfloat y1 = radius * cos(theta1);
            GLfloat z1 = radius * sin(theta1) * sin(phi);

            // Second point on the strip
            GLfloat x2 = radius * sin(theta2) * cos(phi);
            GLfloat y2 = radius * cos(theta2);
            GLfloat z2 = radius * sin(theta2) * sin(phi);
            glTexCoord2d(0, 0);
            glVertex3f(z + z1, y + y1, x + x1);  // First point of the strip
            glTexCoord2d(0.5, 0);
            glVertex3f(z + z2, y + y2, x + x2);  // Second point of the strip
        }
        glEnd();
    }
}
void PrimitiveDrawer::drawHalfSphere(GLfloat radius, int slices, int stacks, float firstVertex[3]) {

    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    for (int i = stacks / 2; i <= stacks; ++i) {  // Loop over the lower half (stacks/2 to stacks)
        GLfloat theta1 = i * 3.145 / stacks;       // First latitude (theta)
        GLfloat theta2 = (i + 1) * 3.145 / stacks; // Next latitude (theta)

        glBegin(GL_TRIANGLE_STRIP);
        //glColor3ub(255,255,0);

        for (int j = 0; j <= slices / 2; ++j) {       // Loop over slices (longitude)
            GLfloat phi = j * 2 * 3.145 / slices;  // Longitude (phi)

            // First point on the strip
            GLfloat x1 = radius * sin(theta1) * cos(phi);
            GLfloat y1 = radius * cos(theta1);
            GLfloat z1 = radius * sin(theta1) * sin(phi);

            // Second point on the strip
            GLfloat x2 = radius * sin(theta2) * cos(phi);
            GLfloat y2 = radius * cos(theta2);
            GLfloat z2 = radius * sin(theta2) * sin(phi);
            glVertex3f(x + x1, y + y1, z + z1);  // First point of the strip
            glVertex3f(x + x2, y + y2, z + z2);  // Second point of the strip
        }
        glEnd();
    }
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x, y, z);
    for (int i = 0; i <= slices; i++) {
        float angle = 2.0f * 3.14159f * i / slices;
        float x1 = radius * cos(angle) + x;
        float z1 = radius * sin(angle) + z;
        //glColor3ub(0, 255, 0);
        glVertex3f(x1, y, z1);
    }
    glEnd();
}
void PrimitiveDrawer::drawRectPrismWalled2Front(float l, float w, float h, float firstVertex[3]) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);

    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(10, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(10, 0.45);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 0.45);
    glVertex3f(x, y + h, z);           // (x, y + h, z)


    // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)


    // Top face
    glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(6, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(6, 2);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 2);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glFlush();
    glEnd();

}
void PrimitiveDrawer::drawRectPrismWalled2(float l, float w, float h, float firstVertex[3], Texture& wallTexture) {
    wallTexture.Use();
    // Front face
    glVertex3f(0, 0, 0);               // (0, 0, 0)
    glVertex3f(l, 0, 0);               // (l, 0, 0)
    glVertex3f(l, h, 0);               // (l, h, 0)
    glVertex3f(0, h, 0);               // (0, h, 0)

    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);

    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(10, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(10, 0.45);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 0.45);
    glVertex3f(x, y + h, z);           // (x, y + h, z)


    // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)


    // Top face
    glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(6, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(6, 2);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 2);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glFlush();
    glEnd();

}

void PrimitiveDrawer::drawRectPrismWalled(float l, float w, float h, float firstVertex[3], Texture& wallTexture) {
    wallTexture.Use();

    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);

    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(0.8, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(0.8, 1.5);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 1.5);
    glVertex3f(x, y + h, z);           // (x, y + h, z)


    // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)


    // Top face
    glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(0.8, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0.8, 1.5);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1.5);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glFlush();
    glEnd();

}

void PrimitiveDrawer::drawRectPrismWalledFront(float l, float w, float h, float firstVertex[3]) {

    // Front face
    glVertex3f(0, 0, 0);               // (0, 0, 0)
    glVertex3f(l, 0, 0);               // (l, 0, 0)
    glVertex3f(l, h, 0);               // (l, h, 0)
    glVertex3f(0, h, 0);               // (0, h, 0)

    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);

    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(0.8, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(0.8, 1.5);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 1.5);
    glVertex3f(x, y + h, z);           // (x, y + h, z)


    // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)


    // Top face
    glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(0.8, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0.8, 1.5);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1.5);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glFlush();
    glEnd();

}
void PrimitiveDrawer::drawFrontDoor(float l, float w, float h, float firstVertex[3], Texture& doorTexture, float rotationAngle) {
    doorTexture.Use();
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);
    // Front face
    //glColor3ub(255, 255, 0);
    glPushMatrix();
    glTranslatef(x + l, y, z);        // Move to the hinge position (front right edge of the door)
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f); // Rotate around the Y-axis (vertical axis)
    glTranslatef(-(x + l), -y, -z);  // Move back to the original position

    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
    glTexCoord2d(0, 0);
    glVertex3d(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0);
    glVertex3d(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 1);
    glVertex3d(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 1);
    glVertex3d(x, y + h, z);
    glPopMatrix();// (x, y + h, z)
    //glColor3ub(255,255,255);
    glFlush();
    glEnd();
}
void PrimitiveDrawer::drawDoorBetween(float l, float w, float h, float firstVertex[3], Texture& doorTexture, float rotationAngle) {
    doorTexture.Use();
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);
    //// Front face
    ////glColor3ub(255, 255, 0);
    glPushMatrix();
    glTranslatef(x + l, y, z);        // Move to the hinge position (front right edge of the door)
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f); // Rotate around the Y-axis (vertical axis)
    glTranslatef(-(x + l), -y, -z);  // Move back to the original position
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
    glTexCoord2d(0, 0);
    glVertex3d(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0);
    glVertex3d(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 1);
    glVertex3d(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 1);
    glVertex3d(x, y + h, z);
    glPopMatrix();// (x, y + h, z)
    //glColor3ub(255,255,255);

    //glColor3ub(255, 255, 0);

    // Back face
    glVertex3d(x, y, z - w);           // (x, y, z - w)
    glVertex3d(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3d(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3d(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Top face
    //glTexCoord2d(0, 0);
    glVertex3d(x, y + h, z);           // (x, y + h, z)
    //glTexCoord2d(6,0);
    glVertex3d(x + l, y + h, z);       // (x + l, y + h, z)
    //glTexCoord2d(6,2);
    glVertex3d(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    //glTexCoord2d(0,2);
    glVertex3d(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Bottom face
    glVertex3d(x, y, z);               // (x, y, z)
    glVertex3d(x + l, y, z);           // (x + l, y, z)
    glVertex3d(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3d(x, y, z - w);           // (x, y, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Right face
    glTexCoord2d(0, 0);
    glVertex3d(x + l, y, z);  // (x + l, y, z)
    glTexCoord2d(0, 1);
    glVertex3d(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3d(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(1, 0);
    glVertex3d(x + l, y, z - w);       // (x + l, y, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Left face
    glTexCoord2d(0, 0);
    glVertex3d(x, y, z);               // (x, y, z)
    glTexCoord2d(0, 1);
    glVertex3d(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3d(x, y + h, z - w);       // (x, y + h, z - w)
    glTexCoord2d(1, 0);
    glVertex3d(x, y, z - w);           // (x, y, z - w)
    glFlush();
    glEnd();

}
void PrimitiveDrawer::drawPackageR(float l, float w, float h, float firstVertex[3]) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);

    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    glFlush();
    glEnd();
}
void PrimitiveDrawer::drawPackage(float l, float w, float h, float firstVertex[3]) {



    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);
    // Front face
    //glColor3ub(255, 255, 22);
    //glTexCoord2d(0,0);
    glVertex3f(x, y, z);               // (x, y, z)
    //glTexCoord2d(1,0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    //glTexCoord2d(1,1);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    //glTexCoord2d(0,1);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    //glColor3ub(0, 0, 0);


    //glColor3ub(255, 255, 0);

    // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Top face
    //glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    //glTexCoord2d(6,0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    //glTexCoord2d(6,2);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    //glTexCoord2d(0,2);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    glFlush();
    glEnd();

}

void PrimitiveDrawer::drawRectPrismWithFront(float l, float w, float h, float firstVertex[3]) {

    // Front face
    glVertex3f(0, 0, 0);               // (0, 0, 0)
    glVertex3f(l, 0, 0);               // (l, 0, 0)
    glVertex3f(l, h, 0);               // (l, h, 0)
    glVertex3f(0, h, 0);               // (0, h, 0)

    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);
    // Front face
    //glColor3ub(255, 255, 22);



    //glColor3ub(255, 255, 0);

    // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Top face
    //glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    //glTexCoord2d(6,0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    //glTexCoord2d(6,2);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    //glTexCoord2d(0,2);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Right face
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    //glTexCoord2d(0,0);
    glVertex3f(x, y, z);               // (x, y, z)
    //glTexCoord2d(1,0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    //glTexCoord2d(1,1);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    //glTexCoord2d(0,1);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    //glColor3ub(0, 0, 0);
    glFlush();
    glEnd();

}

void PrimitiveDrawer::drawTexturedPrism(float l, float w, float h, float firstVertex[3], Texture& texture) {
    texture.Use();
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);
    // Front face
    glColor3ub(255, 255, 255);
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(3, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(3, 3);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 3);
    glVertex3f(x, y + h, z);           // (x, y + h, z)


    // Back face
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glTexCoord2d(3, 0);
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glTexCoord2d(3, 3);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 3);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);


    // Top face
    glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);

    // Bottom face
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(3, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(3, 3);
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glTexCoord2d(0, 3);
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face
    glTexCoord2d(0, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    //glColor3ub(0, 0, 0);

    // Left face
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glFlush();
    glEnd();

}

void PrimitiveDrawer::drawRotatedDoor(float l, float w, float h, float firstVertex[3]) {


    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glBegin(GL_QUADS);

    //glColor3ub(0, 0, 0);

    //glColor3ub(255, 255, 0);

    // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Top face
    //glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    //glTexCoord2d(6,0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    //glTexCoord2d(6,2);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    //glTexCoord2d(0,2);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Right face
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    //glColor3ub(0, 0, 0);
    //glColor3ub(255, 255, 0);

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);
    // Front face
  //glColor3ub(255, 255, 0);

    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)

    glTexCoord2d(1, 1);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 1);
    glVertex3f(x, y + h, z);           // (x, y + h, z)// (x, y, z - w)
    glFlush();
    glEnd();

}
void PrimitiveDrawer::drawFan(float height, float width, float length, float startVertex[3])
{
    float x = startVertex[0];
    float y = startVertex[1];
    float z = startVertex[2];

    // Position the fan at the start vertex
    glPushMatrix();
    glTranslatef(x, y, z);

    // Scale the fan based on the given dimensions
    glScalef(length, height, width);

    // Draw the base cube
    glPushMatrix();
    glColor3f(1, 1, 1);
    glScalef(1, 1.2, 1);
    glScalef(0.5, 0.4, 0.5);
    glTranslatef(0, -2.0, 0);
    glScalef(1.0f, 0.7f, 1.0f);
    glTranslatef(0, -0.5, 0);
    glutSolidCube(1);
    glPopMatrix();

    // Rotate the fan blades
    //glPushMatrix();
    //glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);

    // Draw central cylinder
    glPushMatrix();
    glTranslatef(0, -1.05, 0);
    glScalef(0.15, 0.15, 0.15);
    glTranslatef(0.0f, -2.2f, 0.0f);
    glBegin(GL_QUAD_STRIP);
    for (int j = 0; j <= 360; j += DEF_D) {
        glColor3f(0.302, 0.149, 0.0);
        glVertex3f(cos(j), +1, sin(j));
        glColor3f(0.6, 0.302, 0.0);
        glVertex3f(cos(j), -1, sin(j));
    }
    glEnd();
    glPopMatrix();

    // Draw the fan's torus
    glPushMatrix();
    glColor3f(.3, .3, .3);
    glRotatef(90, 1, 0, 0);
    glTranslatef(0, 0, 1.55);
    glScalef(.25, .25, .25);
    glutSolidTorus(.1, .72, 25, 25);
    glPopMatrix();

    // Draw the fan blades
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glRotatef(i * 90, 0, 1, 0);

        // Draw a single blade
        glPushMatrix();
        glColor3f(0.0, 0.0, 0.4);
        glTranslatef(-1, -1.55, 0);
        glScalef(2.5, .1, .75);
        glutSolidCube(.5);
        glPopMatrix();

        // Draw blade details
        glPushMatrix();
        glTranslatef(0, -1.55, 0);
        glScalef(0.05, .11, .05);
        glRotatef(90, 1, 0, 0);
        glRotatef(90, 0, 1, 0);
        glTranslatef(0, 0, -5);
        glScalef(1, 1, 2.4);
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= 360; j += DEF_D) {
            glColor3f(.3, .3, .3);
            glVertex3f(cos(j), +1, sin(j));
            glColor3f(.7, .7, .7);
            glVertex3f(cos(j), -1, sin(j));
        }
        glEnd();
        glPopMatrix();

        glPopMatrix();
    }

    glPopMatrix(); // End rotation for blades
    glPopMatrix(); // End position transform
}


// Function to draw a rectangular prism
void PrimitiveDrawer::drawRectPrism(float l, float w, float h, float firstVertex[3]) {
    /*
   // Front face
   glVertex3f(0, 0, 0);               // (0, 0, 0)
   glVertex3f(l, 0, 0);               // (l, 0, 0)
   glVertex3f(l, h, 0);               // (l, h, 0)
   glVertex3f(0, h, 0);               // (0, h, 0)
   */
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);


      // Front face
      glVertex3f(x, y, z);               // (x, y, z)
      glVertex3f(x + l, y, z);           // (x + l, y, z)
      glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
      glVertex3f(x, y + h, z);           // (x, y + h, z)
      
      glColor3ub(0, 0, 0);

      // Back face
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 255, 0);

    // Top face
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    //glColor3ub(0, 255, 190);

    // Bottom face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    // Left face
    glVertex3f(x, y, z);               // (x, y, z)
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glFlush();

    glEnd();



    glFlush();
}
void PrimitiveDrawer::drawRectPrismw(float l, float w, float h, float firstVertex[3], Texture& wallTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    int divisions = 30;

    float smallL = l / divisions;  // Length of each smaller rectangular prism

    // Activate the texture
    wallTexture.Use();  // Use the provided texture (Assuming the Texture class has a Use() method)

    // Loop through each division
    for (int i = 0; i < divisions; i++) {
        float currentX = x + i * smallL;  // Calculate the current x-position for each division

        glBegin(GL_QUADS);
        glColor3ub(255,255,255);
        // Front face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z);               // (currentX, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, z);      // (currentX + smallL, y, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z);  // (currentX + smallL, y + h, z)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, z);           // (currentX, y + h, z)

        // Back face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z - w);           // (currentX, y, z - w)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, z - w);  // (currentX + smallL, y, z - w)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z - w); // (currentX + smallL, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, z - w);       // (currentX, y + h, z - w)

        // Top face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y + h, z);           // (currentX, y + h, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y + h, z);  // (currentX + smallL, y + h, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z - w); // (currentX + smallL, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, z - w);       // (currentX, y + h, z - w)

        // Bottom face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z);               // (currentX, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, z);      // (currentX + smallL, y, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y, z - w);  // (currentX + smallL, y, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y, z - w);           // (currentX, y, z - w)

        // Right face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX + smallL, y, z);      // (currentX + smallL, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y + h, z);  // (currentX + smallL, y + h, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z - w); // (currentX + smallL, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX + smallL, y, z - w);  // (currentX + smallL, y, z - w)

        // Left face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z);               // (currentX, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX, y + h, z);           // (currentX, y + h, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX, y + h, z - w);       // (currentX, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y, z - w);           // (currentX, y, z - w)

        glEnd();
    }

    glFlush();
}
void PrimitiveDrawer::drawRectPrismwl(float l, float w, float h, float firstVertex[3], Texture& wallTexture, int lengthDivisions, int widthDivisions) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    float smallL = l / lengthDivisions;  // Length of each smaller rectangular prism section along the length
    float smallW = w / widthDivisions;   // Width of each smaller rectangular prism section along the width

    // Activate the texture
    wallTexture.Use();  // Use the provided texture (Assuming the Texture class has a Use() method)

    // Loop through each division along the length
    for (int i = 0; i < lengthDivisions; i++) {
        float currentX = x + i * smallL;  // Calculate the current x-position for each division along the length

        // Loop through each division along the width
        for (int j = 0; j < widthDivisions; j++) {
            float currentZ = z - j * smallW;  // Calculate the current z-position for each division along the width

            glBegin(GL_QUADS);
            glColor3ub(255, 255, 255);

            // Front face
            glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z);               // (currentX, y, z)
            glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, z);      // (currentX + smallL, y, z)
            glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z);  // (currentX + smallL, y + h, z)
            glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, z);           // (currentX, y + h, z)

            // Back face
            glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, currentZ - smallW); // (currentX, y, currentZ - smallW)
            glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, currentZ - smallW);  // (currentX + smallL, y, currentZ - smallW)
            glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, currentZ - smallW); // (currentX + smallL, y + h, currentZ - smallW)
            glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, currentZ - smallW); // (currentX, y + h, currentZ - smallW)

            // Top face
            glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y + h, currentZ);         // (currentX, y + h, z)
            glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y + h, currentZ); // (currentX + smallL, y + h, z)
            glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, currentZ - smallW); // (currentX + smallL, y + h, z - smallW)
            glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, currentZ - smallW); // (currentX, y + h, z - smallW)

            // Bottom face
            glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, currentZ);         // (currentX, y, z)
            glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, currentZ); // (currentX + smallL, y, z)
            glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y, currentZ - smallW); // (currentX + smallL, y, z - smallW)
            glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y, currentZ - smallW); // (currentX, y, z - smallW)

            // Right face
            glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX + smallL, y, currentZ);   // (currentX + smallL, y, z)
            glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y + h, currentZ); // (currentX + smallL, y + h, z)
            glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, currentZ - smallW); // (currentX + smallL, y + h, z - smallW)
            glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX + smallL, y, currentZ - smallW);   // (currentX + smallL, y, z - smallW)

            // Left face
            glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, currentZ);            // (currentX, y, z)
            glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX, y + h, currentZ);        // (currentX, y + h, z)
            glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX, y + h, currentZ - smallW); // (currentX, y + h, z - smallW)
            glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y, currentZ - smallW);   // (currentX, y, z - smallW)

            glEnd();
        }
    }

    glFlush();
}
void PrimitiveDrawer::drawRectPrismU(float l, float w, float h, float firstVertex[3], Texture& wallTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    int divisions = 30;

    float smallL = l / divisions;  // Length of each smaller rectangular prism

    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Activate the texture
    wallTexture.Use();  // Use the provided texture (Assuming the Texture class has a Use() method)

    // Set the color with transparency (e.g., 255, 255, 255, 128 for 50% transparency)
    glColor4ub(255, 255, 255, 180); // RGBA (255,255,255) with 128 alpha for semi-transparency

    // Loop through each division
    for (int i = 0; i < divisions; i++) {
        float currentX = x + i * smallL;  // Calculate the current x-position for each division

        glBegin(GL_QUADS);

        // Front face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z);               // (currentX, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, z);      // (currentX + smallL, y, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z);  // (currentX + smallL, y + h, z)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, z);           // (currentX, y + h, z)

        // Back face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z - w);           // (currentX, y, z - w)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, z - w);  // (currentX + smallL, y, z - w)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z - w); // (currentX + smallL, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, z - w);       // (currentX, y + h, z - w)

        // Top face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y + h, z);           // (currentX, y + h, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y + h, z);  // (currentX + smallL, y + h, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z - w); // (currentX + smallL, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, z - w);       // (currentX, y + h, z - w)

        // Bottom face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z);               // (currentX, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y, z);      // (currentX + smallL, y, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y, z - w);  // (currentX + smallL, y, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y, z - w);           // (currentX, y, z - w)

        // Right face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX + smallL, y, z);      // (currentX + smallL, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + smallL, y + h, z);  // (currentX + smallL, y + h, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + smallL, y + h, z - w); // (currentX + smallL, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX + smallL, y, z - w);  // (currentX + smallL, y, z - w)

        // Left face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y, z);               // (currentX, y, z)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX, y + h, z);           // (currentX, y + h, z)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX, y + h, z - w);       // (currentX, y + h, z - w)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y, z - w);           // (currentX, y, z - w)

        glEnd();
    }

    glFlush();

    // Disable blending to restore default behavior
    glDisable(GL_BLEND);
}
void PrimitiveDrawer::drawRectPrismz(float l, float w, float h, float firstVertex[3], Texture& wallTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    int divisions = 30;

    float smallZ = l / divisions;  // Length of each smaller rectangular prism along the z-axis

    // Activate the texture
    wallTexture.Use();  // Use the provided texture (Assuming the Texture class has a Use() method)

    // Loop through each division along the Z-axis
    for (int i = 0; i < divisions; i++) {
        float currentZ = z - i * smallZ;  // Calculate the current z-position for each division

        glBegin(GL_QUADS);

        // Front face (texturing along the Z-axis)
        glTexCoord2f((float)i / divisions, 0.0f); glVertex3f(x, y, currentZ);               // (x, y, currentZ)
        glTexCoord2f((float)(i + 1) / divisions, 0.0f); glVertex3f(x + w, y, currentZ);     // (x + w, y, currentZ)
        glTexCoord2f((float)(i + 1) / divisions, 1.0f); glVertex3f(x + w, y + h, currentZ); // (x + w, y + h, currentZ)
        glTexCoord2f((float)i / divisions, 1.0f); glVertex3f(x, y + h, currentZ);           // (x, y + h, currentZ)

        // Back face (texturing along the Z-axis)
        glTexCoord2f((float)i / divisions, 0.0f); glVertex3f(x, y, currentZ - smallZ);           // (x, y, currentZ - smallZ)
        glTexCoord2f((float)(i + 1) / divisions, 0.0f); glVertex3f(x + w, y, currentZ - smallZ);  // (x + w, y, currentZ - smallZ)
        glTexCoord2f((float)(i + 1) / divisions, 1.0f); glVertex3f(x + w, y + h, currentZ - smallZ); // (x + w, y + h, currentZ - smallZ)
        glTexCoord2f((float)i / divisions, 1.0f); glVertex3f(x, y + h, currentZ - smallZ);         // (x, y + h, currentZ - smallZ)

        // Top face (texturing along the Z-axis)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y + h, currentZ);           // (x, y + h, currentZ)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + w, y + h, currentZ);       // (x + w, y + h, currentZ)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + w, y + h, currentZ - smallZ); // (x + w, y + h, currentZ - smallZ)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + h, currentZ - smallZ);  // (x, y + h, currentZ - smallZ)

        // Bottom face (texturing along the Z-axis)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, currentZ);               // (x, y, currentZ)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + w, y, currentZ);           // (x + w, y, currentZ)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + w, y, currentZ - smallZ);  // (x + w, y, currentZ - smallZ)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, currentZ - smallZ);      // (x, y, currentZ - smallZ)

        // Right face (texturing along the Z-axis)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x + w, y, currentZ);           // (x + w, y, currentZ)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + w, y + h, currentZ);       // (x + w, y + h, currentZ)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + w, y + h, currentZ - smallZ); // (x + w, y + h, currentZ - smallZ)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x + w, y, currentZ - smallZ);  // (x + w, y, currentZ - smallZ)

        // Left face (texturing along the Z-axis)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, currentZ);               // (x, y, currentZ)
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x, y + h, currentZ);           // (x, y + h, currentZ)
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x, y + h, currentZ - smallZ);  // (x, y + h, currentZ - smallZ)
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, currentZ - smallZ);      // (x, y, currentZ - smallZ)

        glEnd();
    }

    glFlush();
}
void drawPost(float x, float height) {
    float baseWidth = 0.1f;  // Thickness of the post

    glBegin(GL_QUADS);

    // Front face
    glVertex3f(x - baseWidth, 0.0f, 0.0f);  // Bottom left
    glVertex3f(x + baseWidth, 0.0f, 0.0f);  // Bottom right
    glVertex3f(x + baseWidth, height, 0.0f);  // Top right
    glVertex3f(x - baseWidth, height, 0.0f);  // Top left

    // Back face
    glVertex3f(x - baseWidth, 0.0f, -0.1f);  // Bottom left
    glVertex3f(x + baseWidth, 0.0f, -0.1f);  // Bottom right
    glVertex3f(x + baseWidth, height, -0.1f);  // Top right
    glVertex3f(x - baseWidth, height, -0.1f);  // Top left

    glEnd();
}

// Function to draw a panel between two posts
void drawPanel(float x1, float x2, float height) {
    glBegin(GL_LINES);

    // Vertical lines representing the bars of the fence
    int numBars = 5;
    float step = (x2 - x1) / (numBars + 1);

    for (int i = 1; i <= numBars; i++) {
        float x = x1 + i * step;
        glVertex3f(x, 0.0f, 0.0f);    // Bottom point
        glVertex3f(x, height, 0.0f);  // Top point
    }

    glEnd();
}

// Function to draw the full fence by combining posts and panels
void PrimitiveDrawer::drawFence(float totalLength, float postSpacing, float postHeight) {
    float currentX = 0.0f;

    // Draw the first post
    drawPost(currentX, postHeight);

    // Continue drawing posts and panels
    while (currentX + postSpacing < totalLength) {
        float nextX = currentX + postSpacing;

        // Draw panel between current and next post
        drawPanel(currentX, nextX, postHeight);

        // Draw the next post
        drawPost(nextX, postHeight);

        currentX = nextX;
    }
}
void drawRectPrismwTwoTextures(float length, float width, float height, float start[3],
    Texture& texture1, Texture& texture2, bool useTexture2ForFaces[6]) {
    // Extract starting coordinates
    float x = start[0];
    float y = start[1];
    float z = start[2];

    // Define the vertices of the rectangular prism
    float vertices[8][3] = {
        {x, y, z},                  // 0: Bottom-left-front
        {x + length, y, z},         // 1: Bottom-right-front
        {x + length, y + height, z},// 2: Top-right-front
        {x, y + height, z},         // 3: Top-left-front
        {x, y, z - width},          // 4: Bottom-left-back
        {x + length, y, z - width}, // 5: Bottom-right-back
        {x + length, y + height, z - width}, // 6: Top-right-back
        {x, y + height, z - width}  // 7: Top-left-back
    };

    // Define the faces of the rectangular prism
    int faces[6][4] = {
        {0, 1, 2, 3}, // Front face
        {1, 5, 6, 2}, // Right face
        {5, 4, 7, 6}, // Back face
        {4, 0, 3, 7}, // Left face
        {3, 2, 6, 7}, // Top face
        {4, 5, 1, 0}  // Bottom face
    };

    // Draw each face with the appropriate texture
    for (int i = 0; i < 6; i++) {
        if (useTexture2ForFaces[i]) {
            texture2.Use(); // Use the second texture for this face
        }
        else {
            texture1.Use(); // Use the first texture for this face
        }

        glBegin(GL_QUADS);
        for (int j = 0; j < 4; j++) {
            int vertexIndex = faces[i][j];
            glTexCoord2f(j % 2, j / 2); // Simple texture coordinates
            glVertex3fv(vertices[vertexIndex]);
        }
        glEnd();
    }
}

void PrimitiveDrawer::drawMallWithDoor(float l, float w, float h,
    float firstVertex[3], Texture& wallTexture,
    Texture& doorTexture, float doorWidth, float doorHeight,
    float doorOpenAmount) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    // Calculate the center position of the door along the x-axis
    float doorCenterX = x + l / 2.0f;

    // Calculate the start and end positions of the door
    float doorStartX = doorCenterX - doorWidth / 2.0f;
    float doorEndX = doorCenterX + doorWidth / 2.0f;

    // Calculate the start and end positions of the left and right wall segments
    float leftSegmentEndX = doorStartX;
    float rightSegmentStartX = doorEndX;

    // Length of the left and right wall segments
    float leftSegmentLength = leftSegmentEndX - x;
    float rightSegmentLength = l - (rightSegmentStartX - x);

    // Number of divisions
    int divisions = 1;
    float leftSegmentDivisionWidth = leftSegmentLength / divisions;
    float rightSegmentDivisionWidth = rightSegmentLength / divisions;

    // --- Draw Left Rectangular Prism (without right face) ---
    wallTexture.Use();
    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);

    // Back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z - w);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(leftSegmentEndX, y, z - w);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(leftSegmentEndX, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + h, z - w);

    // Front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(leftSegmentEndX, y, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(leftSegmentEndX, y + h, z);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + h, z);

    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y + h, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(leftSegmentEndX, y + h, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(leftSegmentEndX, y + h, z - w);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y + h, z - w);

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(leftSegmentEndX, y, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(leftSegmentEndX, y, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, z - w);

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x, y, z - w);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + h, z);

    glEnd();

    // --- Draw Right Rectangular Prism (without left face) ---
    glBegin(GL_QUADS);

    // Back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(rightSegmentStartX, y, z - w);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y, z - w);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(rightSegmentStartX, y + h, z - w);

    // Front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(rightSegmentStartX, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l, y + h, z);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(rightSegmentStartX, y + h, z);

    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(rightSegmentStartX, y + h, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y + h, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(rightSegmentStartX, y + h, z - w);

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(rightSegmentStartX, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l, y, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(rightSegmentStartX, y, z - w);

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x + l, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y, z - w);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x + l, y + h, z);

    glEnd();

    // --- Draw Middle Rectangular Prism (above the door) ---
    glBegin(GL_QUADS);

    // Back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorStartX, y + doorHeight, z - w);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorEndX, y + doorHeight, z - w);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorEndX, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorStartX, y + h, z - w);

    // Front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorStartX, y + doorHeight, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorEndX, y + doorHeight, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorEndX, y + h, z);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorStartX, y + h, z);

    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorStartX, y + h, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorEndX, y + h, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorEndX, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorStartX, y + h, z - w);

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorStartX, y + doorHeight, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorEndX, y + doorHeight, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorEndX, y + doorHeight, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorStartX, y + doorHeight, z - w);

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorStartX, y + doorHeight, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorStartX, y + doorHeight, z - w);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorStartX, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorStartX, y + h, z);

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorEndX, y + doorHeight, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorEndX, y + doorHeight, z - w);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorEndX, y + h, z - w);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorEndX, y + h, z);

    glEnd();

    // --- Draw Door as a Rectangular Prism ---
    doorTexture.Use();
    glPushMatrix();

    // Calculate door translation based on doorOpenAmount
    float doorTranslation = doorOpenAmount * (doorWidth / 2.0f);

    // Left door part
    glTranslatef(doorStartX - doorTranslation, y, z - 0.2f); // Start at z + 0.2
    glBegin(GL_QUADS);

    // Front face (facing outside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorWidth / 2.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorWidth / 2.0f, doorHeight, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);

    // Back face (facing inside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorWidth / 2.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorWidth / 2.0f, doorHeight, -(w - 0.4f));
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, -(w - 0.4f));

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, -(w - 0.4f));

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorWidth / 2.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorWidth / 2.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorWidth / 2.0f, doorHeight, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorWidth / 2.0f, doorHeight, -(w - 0.4f));

    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, doorHeight, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorWidth / 2.0f, doorHeight, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorWidth / 2.0f, doorHeight, -(w - 0.4f));
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, -(w - 0.4f));

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorWidth / 2.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorWidth / 2.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, 0.0f, -(w - 0.4f));

    glEnd();
    glPopMatrix();

    // Right door part
    glPushMatrix();
    glTranslatef(doorEndX + doorTranslation, y, z - 0.2f); // Start at z + 0.2
    glBegin(GL_QUADS);

    // Front face (facing outside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-doorWidth / 2.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-doorWidth / 2.0f, doorHeight, 0.0f);

    // Back face (facing inside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-doorWidth / 2.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, -(w - 0.4f));
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-doorWidth / 2.0f, doorHeight, -(w - 0.4f));

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-doorWidth / 2.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-doorWidth / 2.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-doorWidth / 2.0f, doorHeight, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-doorWidth / 2.0f, doorHeight, -(w - 0.4f));

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, -(w - 0.4f));

    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-doorWidth / 2.0f, doorHeight, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, doorHeight, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, -(w - 0.4f));
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-doorWidth / 2.0f, doorHeight, -(w - 0.4f));

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-doorWidth / 2.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, 0.0f, -(w - 0.4f));
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-doorWidth / 2.0f, 0.0f, -(w - 0.4f));

    glEnd();
    glPopMatrix();
}
void PrimitiveDrawer::drawBuilding(float floorHeight, int numFloors, float width, float length,
    Texture& frontTexture, Texture& rightTexture, Texture& leftTexture) {
    float totalHeight = numFloors * floorHeight;
    float x = 0.0f;  // You can set the base x position
    float y = 0.0f;  // You can set the base y position (ground level)
    float z = 0.0f;  // You can set the base z position

    for (int i = 0; i < numFloors; i++) {
        float currentFloorY = y + i * floorHeight;

        // Draw front face of the floor with front texture
        frontTexture.Use();  // Activate the front texture
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, currentFloorY, z);                 // Bottom-left
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + length, currentFloorY, z);        // Bottom-right
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + length, currentFloorY + floorHeight, z);  // Top-right
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x, currentFloorY + floorHeight, z);   // Top-left
        glEnd();

        // Draw right face of the floor with right texture
        rightTexture.Use();  // Activate the right texture
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x + length, currentFloorY, z);        // Bottom-left
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + length, currentFloorY, z - width);  // Bottom-right
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + length, currentFloorY + floorHeight, z - width);  // Top-right
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x + length, currentFloorY + floorHeight, z);          // Top-left
        glEnd();

        // Draw left face of the floor with left texture
        leftTexture.Use();  // Activate the left texture
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, currentFloorY, z - width);         // Bottom-left
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x, currentFloorY, z);                 // Bottom-right
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x, currentFloorY + floorHeight, z);   // Top-right
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x, currentFloorY + floorHeight, z - width); // Top-left
        glEnd();

        // Optional: Draw back face (similar to front but opposite z) and top/bottom faces if needed.
    }

    glFlush();
}

void PrimitiveDrawer::drawRoomWithOneDoor(float l, float w, float h, float firstVertex[3],
    Texture& wallTexture, Texture& groundTexture, Texture& topFaceTexture, Texture& glassTexture, Texture& outsideWallTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    float wallThickness = 0.2f; // Static thickness for walls
    float doorHeight = h * 0.75f;  // Assume the door is 75% of the wall's height
    float doorWidth = l * 0.3f;    // Assume the door is 30% of the front wall's length
    float doorXOffset = (l - doorWidth) / 2.0f;  // Center the door horizontally

    // Enable transparency for glass
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // --- Draw Back Wall with Two Textures ---
    float backWallStart[3] = { x, y, z - w - wallThickness };
    bool backWallFaces[6] = { false, false, true, false, false, false }; // Only the back face uses the outside texture
    drawRectPrismwTwoTextures(l, wallThickness, h, backWallStart, wallTexture, outsideWallTexture, backWallFaces);

    // --- Draw Left Wall with Two Textures ---
    float leftWallStart[3] = { x, y, z };
    bool leftWallFaces[6] = { false, true, false, false, false, false }; // Only the right face uses the outside texture
    drawRectPrismwTwoTextures(wallThickness, w + 0.2, h+0.2, leftWallStart, wallTexture, outsideWallTexture, leftWallFaces);

    // --- Draw Right Wall with Two Textures ---
    float rightWallStart[3] = { x + l - wallThickness, y, z };
    bool rightWallFaces[6] = { false, false, false, true, false, false }; // Only the left face uses the outside texture
    drawRectPrismwTwoTextures(wallThickness+0.01, w + 0.2, h+0.2, rightWallStart, wallTexture, outsideWallTexture, rightWallFaces);

    // --- Draw Top Face ---
    topFaceTexture.Use();
    float topFaceStart[3] = { x, y + h, z };
    drawRectPrismw(l, w + wallThickness, wallThickness, topFaceStart, topFaceTexture);

    // --- Draw Bottom Face (floor) ---
    groundTexture.Use();
    float bottomFaceStart[3] = { x, y, z };
    drawRectPrismw(l, w + wallThickness, 0, bottomFaceStart, groundTexture);

    // --- Draw Front Wall (with door and glass) ---
    wallTexture.Use();
    glBegin(GL_QUADS);

    // Left side of the door (front wall)
    glColor3f(1.0f, 1.0f, 1.0f); // Ensure it's opaque here
    glColor4f(1.0f, 1.0f, 1.0f, 0.5f);  // Semi-transparent white for glass
    /*glTexCoord2f(0.0f, 0.0f);*/ glVertex3f(x, y, z);                    // Bottom-left corner
    /*glTexCoord2f(1.0f, 0.0f);*/ glVertex3f(x + doorXOffset, y, z);      // Bottom-right corner before door
    /*glTexCoord2f(1.0f, 1.0f);*/ glVertex3f(x + doorXOffset, y + h, z);  // Top-right corner before door
    /*glTexCoord2f(0.0f, 1.0f);*/ glVertex3f(x, y + h, z);                // Top-left corner

    // Right side of the door (front wall)
    /*glTexCoord2f(0.0f, 0.0f);*/ glVertex3f(x + doorXOffset + doorWidth, y, z);              // Bottom-left corner after door
    /*glTexCoord2f(1.0f, 0.0f);*/ glVertex3f(x + l, y, z);                                   // Bottom-right corner
   /* glTexCoord2f(1.0f, 1.0f);*/ glVertex3f(x + l, y + h, z);                               // Top-right corner
   /* glTexCoord2f(0.0f, 1.0f);*/ glVertex3f(x + doorXOffset + doorWidth, y + h, z);         // Top-left corner after door

    glEnd();

    // --- Draw Glass Above the Door ---
    glassTexture.Use();
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x + doorXOffset, y + doorHeight, z);            // Bottom-left corner above door
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + doorXOffset + doorWidth, y + doorHeight, z);  // Bottom-right corner above door
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + doorXOffset + doorWidth, y + h, z);           // Top-right corner
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x + doorXOffset, y + h, z);                       // Top-left corner above door
    glEnd();

    // Reset color to white (no transparency for subsequent draws)
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    // Disable blending after drawing glass
    glDisable(GL_BLEND);

    glFlush();  // Make sure OpenGL finishes all drawing
}

void PrimitiveDrawer::drawResturant(float l, float w, float h, float firstVertex[3],
    Texture& wallTexture, Texture& groundTexture, Texture& topFaceTexture, Texture& glassTexture, Texture& outsideWallTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    float wallThickness = 0.2f; // Static thickness for walls
    float doorHeight = h * 0.5f;  // Assume the door is 50% of the wall's height
    float doorWidth = l * 0.3f;    // Assume the door is 30% of the front wall's length
    float doorXOffset = (l - doorWidth) / 2.0f;  // Center the door horizontally

    // Enable transparency for glass
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // --- Draw Back Wall with Two Textures ---
    float backWallStart[3] = { x, y, z - w - wallThickness };
    bool backWallFaces[6] = { false, false, true, false, false, false }; // Only the back face uses the outside texture
    drawRectPrismwTwoTextures(l, wallThickness, h, backWallStart, wallTexture, outsideWallTexture, backWallFaces);

    // --- Draw Left Wall with Two Textures ---
    float leftWallStart[3] = { x, y, z };
    bool leftWallFaces[6] = { false, false, false, true, false, false }; // Only the right face uses the outside texture
    drawRectPrismwTwoTextures(wallThickness, w + 0.2, h, leftWallStart, wallTexture, outsideWallTexture, leftWallFaces);

    // --- Draw Right Wall with Two Textures ---
    float rightWallStart[3] = { x + l - wallThickness, y, z };
    bool rightWallFaces[6] = { false, true, false, false, false, false }; // Only the left face uses the outside texture
    drawRectPrismwTwoTextures(wallThickness, w + 0.2, h, rightWallStart, wallTexture, outsideWallTexture, rightWallFaces);

    // --- Draw Top Face ---
    topFaceTexture.Use();
    float topFaceStart[3] = { x, y + h, z };
    drawRectPrismw(l, w + wallThickness, wallThickness, topFaceStart, topFaceTexture);

    // --- Draw Bottom Face (floor) ---
    groundTexture.Use();
    float bottomFaceStart[3] = { x, y, z };
    drawRectPrismw(l, w + wallThickness, wallThickness, bottomFaceStart, groundTexture);

    // --- Draw Front Wall (with door and glass) ---
    wallTexture.Use();
    glBegin(GL_QUADS);

    // Left side of the door (front wall)
    glColor3f(1.0f, 1.0f, 1.0f); // Ensure it's opaque here
    glColor4f(1.0f, 1.0f, 1.0f, 0.5f);  // Semi-transparent white for glass
    /*glTexCoord2f(0.0f, 0.0f);*/ glVertex3f(x, y, z);                    // Bottom-left corner
    /*glTexCoord2f(1.0f, 0.0f);*/ glVertex3f(x + doorXOffset, y, z);      // Bottom-right corner before door
   /* glTexCoord2f(1.0f, 1.0f);*/ glVertex3f(x + doorXOffset, y + h, z);  // Top-right corner before door
    /*glTexCoord2f(0.0f, 1.0f);*/ glVertex3f(x, y + h, z);                // Top-left corner

    // Right side of the door (front wall)
    /*glTexCoord2f(0.0f, 0.0f);*/ glVertex3f(x + doorXOffset + doorWidth, y, z);              // Bottom-left corner after door
    /*glTexCoord2f(1.0f, 0.0f);*/ glVertex3f(x + l, y, z);                                   // Bottom-right corner
    /*glTexCoord2f(1.0f, 1.0f);*/ glVertex3f(x + l, y + h, z);                               // Top-right corner
    /*glTexCoord2f(0.0f, 1.0f);*/ glVertex3f(x + doorXOffset + doorWidth, y + h, z);         // Top-left corner after door

    // Glass above the door
    glassTexture.Use();
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x + doorXOffset, y + doorHeight, z);            // Bottom-left corner above door
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + doorXOffset + doorWidth, y + doorHeight, z);  // Bottom-right corner above door
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + doorXOffset + doorWidth, y + h, z);           // Top-right corner
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x + doorXOffset, y + h, z);                       // Top-left corner above door

    glEnd();

    // Reset color to white (no transparency for subsequent draws)
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    // Disable blending after drawing glass
    glDisable(GL_BLEND);

    glFlush();  // Make sure OpenGL finishes all drawing
}




void PrimitiveDrawer::drawRectPrismPold(float l, float w, float h, float firstVertex[3],
    float door1Start[2], float door1End[2],
    float door2Start[2], float door2End[2], Texture& wallTexture, Texture& groundTexture) {

    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    float doorHeight = 4.4f;

    // Subdivision parameters
    float subdivisionWidth = 1.0f; // Width of each small prism along the wall
    float subdivisionHeight = 1.0f; // Height of each small prism along the wall

    // Activate wall texture
    wallTexture.Use();

    glBegin(GL_QUADS);
    glColor3f(1.0, 1.0, 1.0);

    // Back face (excluding doors), subdivided
    for (float currentX = x; currentX < x + l; currentX += subdivisionWidth) {
        for (float currentY = y; currentY < y + h; currentY += subdivisionHeight) {
            // Only draw sections not part of doors
            if (!((currentX >= door1Start[0] && currentX <= door1End[0]) && currentY <= doorHeight) &&
                !((currentX >= door2Start[0] && currentX <= door2End[0]) && currentY <= doorHeight)) {

                // Adjust to handle remainder areas (if l or h is not divisible by subdivision sizes)
                float width = std::min(subdivisionWidth, (x + l) - currentX);
                float height = std::min(subdivisionHeight, (y + h) - currentY);

                // Draw each subdivided quad
                glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, currentY, z - w);          // Bottom-left
                glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + width, currentY, z - w);  // Bottom-right
                glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + width, currentY + height, z - w);  // Top-right
                glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, currentY + height, z - w); // Top-left
            }
        }
    }

    // Top face (subdivided)
    for (float currentX = x; currentX < x + l; currentX += subdivisionWidth) {
        for (float currentZ = z; currentZ > z - w; currentZ -= subdivisionWidth) {
            // Adjust to handle remainder areas (if l or w is not divisible by subdivision sizes)
            float width = std::min(subdivisionWidth, (x + l) - currentX);
            float depth = std::min(subdivisionWidth, currentZ - (z - w));

            // Draw each subdivided quad
            glTexCoord2f(0.0f, 0.0f); glVertex3f(currentX, y + h, currentZ);            // Bottom-left
            glTexCoord2f(1.0f, 0.0f); glVertex3f(currentX + width, y + h, currentZ);    // Bottom-right
            glTexCoord2f(1.0f, 1.0f); glVertex3f(currentX + width, y + h, currentZ - depth);  // Top-right
            glTexCoord2f(0.0f, 1.0f); glVertex3f(currentX, y + h, currentZ - depth);    // Top-left
        }
    }

    // Right face (subdivided)
    for (float currentY = y; currentY < y + h; currentY += subdivisionHeight) {
        for (float currentZ = z; currentZ > z - w; currentZ -= subdivisionWidth) {
            float height = std::min(subdivisionHeight, (y + h) - currentY);
            float depth = std::min(subdivisionWidth, currentZ - (z - w));

            glTexCoord2f(0.0f, 0.0f); glVertex3f(x + l, currentY, currentZ);               // Bottom-left
            glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, currentY + height, currentZ);      // Top-left
            glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l, currentY + height, currentZ - depth);  // Top-right
            glTexCoord2f(0.0f, 1.0f); glVertex3f(x + l, currentY, currentZ - depth);       // Bottom-right
        }
    }

    // Left face (subdivided)
    for (float currentY = y; currentY < y + h; currentY += subdivisionHeight) {
        for (float currentZ = z; currentZ > z - w; currentZ -= subdivisionWidth) {
            float height = std::min(subdivisionHeight, (y + h) - currentY);
            float depth = std::min(subdivisionWidth, currentZ - (z - w));

            glTexCoord2f(0.0f, 0.0f); glVertex3f(x, currentY, currentZ);                 // Bottom-left
            glTexCoord2f(1.0f, 0.0f); glVertex3f(x, currentY + height, currentZ);        // Top-left
            glTexCoord2f(1.0f, 1.0f); glVertex3f(x, currentY + height, currentZ - depth);    // Top-right
            glTexCoord2f(0.0f, 1.0f); glVertex3f(x, currentY, currentZ - depth);         // Bottom-right
        }
    }

    glEnd();

    // Now bind the ground texture and apply it to the floor face (unchanged)
    groundTexture.Use();  // Assume `groundTexture` is a Texture object

    glBegin(GL_QUADS);

    // Floor face (with ground texture)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);  // Bottom-left corner
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y, z);  // Bottom-right corner
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l, y, z - w);  // Top-right corner
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, z - w);  // Top-left corner

    glEnd();
}

void PrimitiveDrawer::drawCylinder(float radius, float height, int segments, float firstVertex[3]) {
    float x0 = firstVertex[0];
    float y0 = firstVertex[1];
    float z0 = firstVertex[2];
    glBegin(GL_QUAD_STRIP);
    //glColor3ub(255, 255, 0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;
        float x = radius * cos(angle) + x0;
        float z = radius * sin(angle) + z0;
        glVertex3f(x, y0, z);
        glVertex3f(x, y0 + height, z);
    }
    glEnd();

    // قاعدتي الأسطوانة
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x0, y0, z0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;
        float x = radius * cos(angle) + x0;
        float z = radius * sin(angle) + z0;
        //glColor3ub(0, 255, 0);
        glVertex3f(x, y0, z);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x0, y0, z0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;
        float x = radius * cos(angle) + x0;
        float z = radius * sin(angle) + z0;
        //glColor3ub(0, 255, 255);
        glVertex3f(x, y0 + height, z);
    }
    glEnd();
}
void PrimitiveDrawer::drawTexCylinder(float radius, float height, int segments, float firstVertex[3], Texture& texture) {
    float x0 = firstVertex[0];
    float y0 = firstVertex[1];
    float z0 = firstVertex[2];
    texture.Use();
    glBegin(GL_QUAD_STRIP);
    //glColor3ub(255, 255, 0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;
        float x = radius * cos(angle) + x0;
        float z = radius * sin(angle) + z0;
        glTexCoord2d(0, 0);
        glVertex3f(x, y0, z);
        glTexCoord2d(1, 0);
        glVertex3f(x, y0 + height, z);
    }
    glEnd();

    // قاعدتي الأسطوانة
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x0, y0, z0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;
        float x = radius * cos(angle) + x0;
        float z = radius * sin(angle) + z0;
        //glColor3ub(0, 255, 0);
        glVertex3f(x, y0, z);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x0, y0, z0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;
        float x = radius * cos(angle) + x0;
        float z = radius * sin(angle) + z0;
        //glColor3ub(0, 255, 255);
        glVertex3f(x, y0 + height, z);
    }
    glEnd();
}
void PrimitiveDrawer::drawOvalTableWithLegte(float topRadiusX, float topRadiusZ, float firstVertex[3], Texture& tabletopTexture) {
    float x = firstVertex[2];
    float y = firstVertex[1];
    float z = firstVertex[0];

    // Bind the tabletop texture
    tabletopTexture.Use();  // Use the texture passed as an argument

    // Draw the oval tabletop (ellipse) at the top of the leg
    glBegin(GL_POLYGON);
    int segments = 40;  // Number of segments to approximate the oval shape

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;  // Angle for each segment
        float vx = topRadiusX * cos(angle) + x;  // X position for the vertex
        float vz = topRadiusZ * sin(angle) + z;  // Z position for the vertex

        // Map the texture coordinates based on the angle
        float texCoordX = (cos(angle) + 1.0f) / 2.0f;  // Normalize for texture (0 to 1)
        float texCoordY = (sin(angle) + 1.0f) / 2.0f;  // Normalize for texture (0 to 1)

        // Apply texture coordinates and vertex
        glTexCoord2f(texCoordX, texCoordY);  // Texture coordinate for this vertex
        glVertex3f(vz, y, vx);  // Vertex position
    }
    glEnd();
}
void PrimitiveDrawer::drawOvalTableWithLeg(float topRadiusX, float topRadiusZ, float firstVertex[3]) {
    float x = firstVertex[2];
    float y = firstVertex[1];
    float z = firstVertex[0];

    // Draw the oval tabletop (ellipse) at the top of the leg
    glBegin(GL_POLYGON);
    //glColor3ub(255, 160, 0); // Tabletop color (yellow)
    int segments = 40;  // Number of segments to approximate the oval shape

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159f * i / segments;
        float vx = topRadiusX * cos(angle) + x;
        float vz = topRadiusZ * sin(angle) + z;
        glVertex3f(vz, y, vx);  // Adjust y to place the tabletop on top of the leg
    }
    glEnd();

}
void PrimitiveDrawer::drawOvalPianot(float l, float w, float h, float firstVertex[3], Texture& wallTexture, Texture& groundTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    int numSegments = 500; // Controls smoothness of the oval shape

    // Draw the front oval (with ground texture)
    groundTexture.Use();  // Use ground texture

    glBegin(GL_POLYGON);
    for (int i = 0; i <= numSegments; i++) {
        float angle = 2 * 3.14 * i / numSegments;
        float dx = (w / 2) * cos(angle);  // X-axis scaled for width
        float dy = (l / 2) * sin(angle);  // Z-axis scaled for length

        // Map the texture coordinates to the angle around the ellipse
        float texCoordX = (cos(angle) + 1.0f) / 2.0f;  // Normalize the angle for texture
        float texCoordY = (sin(angle) + 1.0f) / 2.0f;  // Normalize the angle for texture

        glTexCoord2f(texCoordX, texCoordY); // Texture coordinate
        glVertex3f(x + dy, y, z + dx);      // Vertices along the ellipse
    }
    glEnd();

    // Draw the sides connecting the front and back oval (with wall texture)
    wallTexture.Use();  // Use wall texture for the sides

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= numSegments + 1; i++) {
        float angle = 2 * 3.14 * i / numSegments;
        float dx = (w / 2) * cos(angle);
        float dy = (l / 2) * sin(angle);

        // Map texture coordinates for the sides
        float texCoordX = (cos(angle) + 1.0f) / 2.0f;  // Texture mapping for X (based on angle)
        float texCoordY = (i / float(numSegments));    // Texture mapping for Y (based on height)

        glTexCoord2f(texCoordX, texCoordY);         // Front face vertex texture
        glVertex3f(x + dy, y, z + dx);              // Front face vertex

        glTexCoord2f(texCoordX, texCoordY + 1.0f);  // Corresponding back face texture
        glVertex3f(x + dy, y + h, z + dx);          // Back face vertex
    }
    glEnd();
}
void PrimitiveDrawer::drawOvalPiano(float l, float w, float h, float firstVertex[3]) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    int numSegments = 500; // Controls smoothness of the oval shape

    // Draw the front oval (using the width and half the length to define the elliptical shape)
    glBegin(GL_POLYGON);
    //glColor3ub(255, 255, 0); // Front face color

    for (int i = 0; i <= numSegments; i++) {
        float angle = 2 * 3.14 * i / numSegments;
        float dx = (w / 2) * cos(angle);  // X-axis scaled for width
        float dy = (l / 2) * sin(angle);  // Z-axis scaled for length
        glVertex3f(x + dy, y, z + dx);    // Vertices along the ellipse
    }
    glEnd();

    // Draw the sides connecting the front and back oval
    glBegin(GL_QUAD_STRIP);
    //glColor3ub(0, 0, 255); // Side color

    for (int i = 0; i <= numSegments + 1; i++) {
        float angle = 2 * 3.14 * i / numSegments;
        float dx = (w / 2) * cos(angle);
        float dy = (l / 2) * sin(angle);
        glVertex3f(x + dy, y, z + dx);        // Front face vertex
        glVertex3f(x + dy, y + h, z + dx);    // Corresponding back face vertex
    }
    glEnd();
}
void PrimitiveDrawer::drawTable(float topLength, float topWidth, float topHeight, float legWidth, float legHeight, float legOffsetX, float legOffsetY, float firstVertex[3]) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];
    glColor3ub(255, 255, 255);

    // Draw the table top as a rectangular prism
    drawRectPrismWithFront(topLength, topWidth, topHeight, firstVertex);

    // Coordinates for the legs
    float legVertices[4][3] = {
        {x + legOffsetX, y - legHeight, z - legOffsetY},                           // Bottom-left leg
        {x + topLength - legOffsetX - legWidth, y - legHeight, z - legOffsetY},    // Bottom-right leg
        {x + legOffsetX, y - legHeight, z - topWidth + legOffsetY + legWidth},     // Top-left leg
        {x + topLength - legOffsetX - legWidth, y - legHeight, z - topWidth + legOffsetY + legWidth}  // Top-right leg
    };

    // Draw each leg as a rectangular prism
    for (int i = 0; i < 4; ++i) {
        drawRectPrismWithFront(legWidth, legWidth, legHeight, legVertices[i]);
    }
}
void PrimitiveDrawer::draw3DWall(float length, float height, float thickness, float firstVertex[3], Texture& wallTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    // Activate wall texture
    wallTexture.Use();

    glBegin(GL_QUADS);

    // Front face (interior side of the wall)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);               // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + length, y, z);       // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + length, y + height, z); // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + height, z);       // Top-left

    // Back face (exterior side of the wall)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z - thickness);            // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + length, y, z - thickness);    // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + length, y + height, z - thickness); // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + height, z - thickness);    // Top-left

    // Top face (edge at the top of the wall)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y + height, z);       // Front-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + length, y + height, z); // Front-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + length, y + height, z - thickness); // Back-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + height, z - thickness); // Back-left

    // Bottom face (edge at the bottom of the wall)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);               // Front-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + length, y, z);       // Front-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + length, y, z - thickness); // Back-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, z - thickness);    // Back-left

    // Left face (one side of the wall)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);               // Front-bottom
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x, y + height, z);       // Front-top
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x, y + height, z - thickness); // Back-top
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, z - thickness);    // Back-bottom

    // Right face (other side of the wall)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x + length, y, z);               // Front-bottom
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + length, y + height, z);       // Front-top
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + length, y + height, z - thickness); // Back-top
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x + length, y, z - thickness);    // Back-bottom

    glEnd();
}
void PrimitiveDrawer::drawSplittedDoor(float doorWidth, float doorHeight, float thickness, float x, float y, float z, float openAngle, Texture& doorTexture) {
    float halfDoorWidth = doorWidth / 2.0f;  // Split door into two parts
    float doorDepth = thickness;  // Depth or thickness of the door

    // Enable textures
    doorTexture.Use();

    // Left Door Part
    glPushMatrix();  // Save the current state of transformations

    // Move to the left door's hinge
    glTranslatef(x, y, z);  // Translate to the bottom-left corner of the door
    glRotatef(openAngle, 0.0f, 1.0f, 0.0f);  // Rotate around the Y-axis to "open" the left door

    glBegin(GL_QUADS);
    glColor3f(1.0, 1.0, 1.0);

    // Front face of left door (facing outside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);               // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(halfDoorWidth, 0.0f, 0.0f);      // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(halfDoorWidth, doorHeight, 0.0f); // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);         // Top-left

    // Back face of left door (facing inside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, -doorDepth);               // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(halfDoorWidth, 0.0f, -doorDepth);      // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(halfDoorWidth, doorHeight, -doorDepth); // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, -doorDepth);         // Top-left

    // Other faces (left, right, top, bottom) of left door part
    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, -doorDepth);            // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);                  // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);            // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, -doorDepth);      // Top-left

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(halfDoorWidth, 0.0f, -doorDepth);   // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(halfDoorWidth, 0.0f, 0.0f);         // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(halfDoorWidth, doorHeight, 0.0f);   // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(halfDoorWidth, doorHeight, -doorDepth); // Top-left

    glEnd();
    glPopMatrix();  // Restore the previous state of transformations

    // Right Door Part
    glPushMatrix();  // Save the current state of transformations

    // Move to the right door's hinge
    glTranslatef(x + doorWidth, y, z);  // Translate to the bottom-right corner of the right door
    glRotatef(-openAngle, 0.0f, 1.0f, 0.0f);  // Rotate around the Y-axis to "open" the right door

    glBegin(GL_QUADS);

    // Front face of right door (facing outside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-halfDoorWidth, 0.0f, 0.0f);      // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);               // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);          // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-halfDoorWidth, doorHeight, 0.0f); // Top-left

    // Back face of right door (facing inside)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-halfDoorWidth, 0.0f, -doorDepth);      // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, -doorDepth);               // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, -doorDepth);          // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-halfDoorWidth, doorHeight, -doorDepth); // Top-left

    // Other faces (left, right, top, bottom) of right door part
    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-halfDoorWidth, 0.0f, -doorDepth);   // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-halfDoorWidth, 0.0f, 0.0f);         // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-halfDoorWidth, doorHeight, 0.0f);   // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-halfDoorWidth, doorHeight, -doorDepth); // Top-left

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, -doorDepth);            // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);                  // Bottom-right
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, doorHeight, 0.0f);            // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, doorHeight, -doorDepth);      // Top-left

    glEnd();
    glPopMatrix();  // Restore the previous state of transformations

    glFlush();  // Make sure OpenGL finishes all drawing
}
void PrimitiveDrawer::drawUShape(float width, float length, float height, float firstVertex[3], Texture& topTexture, Texture& bottomTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    // Step 1: Draw the curved sides (vertical walls)
    //glBegin(GL_QUAD_STRIP);
    //// Left side: Draw an arc for the left vertical wall
    //for (float i = 0; i <= 180; i += 5.0f) {  // Increment angle by 5 degrees
    //    float angle = i * 3.14 / 180.0f;  // Convert to radians
    //    float px = x + sin(angle) * width / 2;  // x position
    //    float pz = z - cos(angle) * width / 2; // z position
    //    glTexCoord2f(0.0f, 0.0f); glVertex3f(px, y, pz);  // Bottom of the wall
    //    glTexCoord2f(0.0f, 1.0f); glVertex3f(px, y + height, pz);  // Top of the wall
    //}

    //glEnd();  // End drawing of vertical walls


    glBegin(GL_QUAD_STRIP);
    glColor3f(1.0, 1.0, 1.0);

    for (float i = 0; i <= 180; i += 5.0f) {
        float angle = i * 3.14 / 180.0f;
        float px = x + width - sin(angle) * width / 2;
        float pz = z - cos(angle) * width / 2;
        glTexCoord2f(1.0f, 0.0f); glVertex3f(px, y, pz);  // Bottom of the wall
        glTexCoord2f(1.0f, 1.0f); glVertex3f(px, y + height, pz);  // Top of the wall
    }
    glEnd();  // End drawing of vertical walls

}
void drawStep(float width, float length, float height, Texture& texture) {
    texture.Use();  // Apply the step texture

    glBegin(GL_QUADS);

    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, height, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(width, height, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(width, height, length);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, height, length);

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(width, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(width, 0.0f, length);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, 0.0f, length);

    // Front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, length);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(width, 0.0f, length);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(width, height, length);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, height, length);

    // Back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(width, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(width, height, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, height, 0.0f);

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, 0.0f, length);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, height, length);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f, height, 0.0f);

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(width, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(width, 0.0f, length);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(width, height, length);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(width, height, 0.0f);

    glEnd();
}

void PrimitiveDrawer::drawElectricStaircase(float stepWidth, float stepLength, float stepHeight, float numSteps, float firstVertex[3], float speed, Texture& stepTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f; // Get elapsed time in seconds

    // Step movement factor
    float stepOffset = fmod(time * speed, stepHeight * numSteps);  // Loop the steps back down

    for (int i = 0; i < numSteps; i++) {
        glPushMatrix();  // Save the current matrix state

        // Move the step upwards over time
        glTranslatef(0.0f, stepOffset - (i * stepHeight), 0.0f);

        // Shift the step forward at an incline (so it moves up as well as forward)
        glTranslatef(x + i * stepLength, y + i * stepHeight, z);

        // Draw the step as a rectangular box
        drawStep(stepWidth, stepLength, stepHeight, stepTexture);

        glPopMatrix();  // Restore the previous matrix state
    }
}
//void PrimitiveDrawer::drawMovingEscalator(float stepWidth, float stepLength, int stepCount, float risePerStep, float movementSpeed, float firstVertex[3], Texture& stepTexture, Texture& handrailTexture, Texture& sidePanelTexture) {
//    float x = firstVertex[0];
//    float y = firstVertex[1];
//    float z = firstVertex[2];
//
//    // Movement offset to simulate steps moving upwards
//    float movementOffset = fmod(glutGet(GLUT_ELAPSED_TIME) * 0.001f * movementSpeed, stepLength);  // Step movement offset based on time
//
//    // Bind the texture for steps
//    stepTexture.Use();
//    glBegin(GL_QUADS);
//
//    // Draw each step with a slope in z and y axis
//    for (int i = 0; i < stepCount; ++i) {
//        float stepYOffset = i * risePerStep - movementOffset;  // Vertical offset increases by risePerStep
//        float stepZOffset = i * stepLength;  // Move each step backward along the z-axis
//
//        // Top surface of the step (horizontal plane)
//        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y + stepYOffset, z - stepZOffset);  // Bottom-left corner of the top face
//        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset);  // Bottom-right corner of the top face
//        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset - stepLength);  // Top-right corner
//        glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + stepYOffset, z - stepZOffset - stepLength);  // Top-left corner
//
//        // Front face of the step (vertical plane)
//        glVertex3f(x, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-left of front face
//        glVertex3f(x + stepWidth, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-right of front face
//        glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset);  // Top-right of front face
//        glVertex3f(x, y + stepYOffset, z - stepZOffset);  // Top-left of front face
//
//        // Right side face
//        glVertex3f(x + stepWidth, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-right
//        glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset);  // Top-right
//        glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset - stepLength);  // Back-top-right
//        glVertex3f(x + stepWidth, y + stepYOffset - risePerStep, z - stepZOffset - stepLength);  // Back-bottom-right
//
//        // Left side face
//        glVertex3f(x, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-left
//        glVertex3f(x, y + stepYOffset, z - stepZOffset);  // Top-left
//        glVertex3f(x, y + stepYOffset, z - stepZOffset - stepLength);  // Back-top-left
//        glVertex3f(x, y + stepYOffset - risePerStep, z - stepZOffset - stepLength);  // Back-bottom-left
//    }
//
//    glEnd(); // End drawing steps
//
//    // Now draw the handrails and side panels (as done before)
//    handrailTexture.Use();  // Bind texture for handrails
//    glBegin(GL_QUAD_STRIP);
//
//    // Left handrail curve (along the z-axis)
//    for (float i = 0; i <= stepLength * stepCount; i += 1.0f) {
//        float railYOffset = sin(i * risePerStep * 0.1f);  // Apply gentle slope to the rail height
//        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - 0.2f, y + railYOffset, z - i);  // Left-bottom of the rail
//        glTexCoord2f(0.0f, 1.0f); glVertex3f(x - 0.2f, y + railYOffset + 0.5f, z - i);  // Left-top of the rail
//    }
//
//    glEnd(); // End left handrail
//
//    glBegin(GL_QUAD_STRIP);
//
//    // Right handrail curve
//    for (float i = 0; i <= stepLength * stepCount; i += 1.0f) {
//        float railYOffset = sin(i * risePerStep * 0.1f);
//        glTexCoord2f(0.0f, 0.0f); glVertex3f(x + stepWidth + 0.2f, y + railYOffset, z - i);  // Right-bottom of the rail
//        glTexCoord2f(0.0f, 1.0f); glVertex3f(x + stepWidth + 0.2f, y + railYOffset + 0.5f, z - i);  // Right-top of the rail
//    }
//
//    glEnd(); // End right handrail
//
//    // Draw side panels (glass-like effect)
//    sidePanelTexture.Use();  // Bind texture for side panels
//    glBegin(GL_QUADS);
//
//    // Left side panel
//    glTexCoord2f(0.0f, 0.0f); glVertex3f(x - 0.1f, y, z);  // Bottom-left corner
//    glTexCoord2f(1.0f, 0.0f); glVertex3f(x - 0.1f, y + risePerStep * stepCount, z - stepLength * stepCount);  // Top-left corner
//    glTexCoord2f(1.0f, 1.0f); glVertex3f(x - 0.1f, y + risePerStep * stepCount, z - stepLength * stepCount - stepLength);  // Top-right corner
//    glTexCoord2f(0.0f, 1.0f); glVertex3f(x - 0.1f, y, z - stepLength);  // Bottom-right corner
//
//    // Right side panel
//    glTexCoord2f(0.0f, 0.0f); glVertex3f(x + stepWidth + 0.1f, y, z);  // Bottom-left corner
//    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + stepWidth + 0.1f, y + risePerStep * stepCount, z - stepLength * stepCount);  // Top-left corner
//    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + stepWidth + 0.1f, y + risePerStep * stepCount, z - stepLength * stepCount - stepLength);  // Top-right corner
//    glTexCoord2f(0.0f, 1.0f); glVertex3f(x + stepWidth + 0.1f, y, z - stepLength);  // Bottom-right corner
//
//    glEnd(); // End side panels
//}
//void PrimitiveDrawer::drawMovingEscalator(float stepWidth, float stepLength, int stepCount, float risePerStep, float movementSpeed, float firstVertex[3], Texture& stepTexture, Texture& handrailTexture, Texture& sidePanelTexture) {
//    float x = firstVertex[0];
//    float y = firstVertex[1];
//    float z = firstVertex[2];
//
//    // Movement offset to simulate steps moving upwards
//    float totalMovement = glutGet(GLUT_ELAPSED_TIME) * 0.001f * movementSpeed;  // Movement based on time
//
//    // Looping offset ensures continuous movement by "wrapping" around when the top step reaches the end
//    float movementOffset = fmod(totalMovement, stepLength);  // This will loop the movement back to 0 when it completes one step
//
//    // Bind the texture for steps
//    stepTexture.Use();
//    glBegin(GL_QUADS);
//
//    // Draw each step with a slope in z and y axis
//    for (int i = 0; i < stepCount; ++i) {
//        // Calculate the current y and z position for each step, accounting for movement offset
//        float stepYOffset = (i * risePerStep) - movementOffset;  // y-position decreases as steps move up
//        float stepZOffset = i * stepLength - movementOffset;  // z-position for the backward movement
//
//        // If the step is above the top or below the bottom, wrap around to create the looping effect
//        if (stepZOffset < -stepCount * stepLength) {
//            stepZOffset += stepCount * stepLength;
//            stepYOffset += stepCount * risePerStep;
//        }
//
//        // Top surface of the step (horizontal plane)
//        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y + stepYOffset, z - stepZOffset);  // Bottom-left corner of the top face
//        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset);  // Bottom-right corner of the top face
//        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset - stepLength);  // Top-right corner
//        glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + stepYOffset, z - stepZOffset - stepLength);  // Top-left corner
//
//        // Front face of the step (vertical plane)
//        glVertex3f(x, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-left of front face
//        glVertex3f(x + stepWidth, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-right of front face
//        glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset);  // Top-right of front face
//        glVertex3f(x, y + stepYOffset, z - stepZOffset);  // Top-left of front face
//
//        // Right side face
//        glVertex3f(x + stepWidth, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-right
//        glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset);  // Top-right
//        glVertex3f(x + stepWidth, y + stepYOffset, z - stepZOffset - stepLength);  // Back-top-right
//        glVertex3f(x + stepWidth, y + stepYOffset - risePerStep, z - stepZOffset - stepLength);  // Back-bottom-right
//
//        // Left side face
//        glVertex3f(x, y + stepYOffset - risePerStep, z - stepZOffset);  // Bottom-left
//        glVertex3f(x, y + stepYOffset, z - stepZOffset);  // Top-left
//        glVertex3f(x, y + stepYOffset, z - stepZOffset - stepLength);  // Back-top-left
//        glVertex3f(x, y + stepYOffset - risePerStep, z - stepZOffset - stepLength);  // Back-bottom-left
//    }
//
//    glEnd(); // End drawing steps
//
//    // Now draw the handrails and side panels (as done before)
//    // You can reuse the handrail and side panel drawing logic from the previous implementation
//
//    // Drawing handrails (similar to the previous code)
//    handrailTexture.Use();
//    glBegin(GL_QUAD_STRIP);
//
//    for (float i = 0; i <= stepLength * stepCount; i += 1.0f) {
//        float railYOffset = sin(i * risePerStep * 0.1f);  // Apply gentle slope to the rail height
//        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - 0.2f, y + railYOffset, z - i);  // Left-bottom of the rail
//        glTexCoord2f(0.0f, 1.0f); glVertex3f(x - 0.2f, y + railYOffset + 0.5f, z - i);  // Left-top of the rail
//    }
//
//    glEnd();  // End left handrail
//
//    glBegin(GL_QUAD_STRIP);
//
//    for (float i = 0; i <= stepLength * stepCount; i += 1.0f) {
//        float railYOffset = sin(i * risePerStep * 0.1f);  // Right rail slope
//        glTexCoord2f(0.0f, 0.0f); glVertex3f(x + stepWidth + 0.2f, y + railYOffset, z - i);  // Right-bottom of the rail
//        glTexCoord2f(0.0f, 1.0f); glVertex3f(x + stepWidth + 0.2f, y + railYOffset + 0.5f, z - i);  // Right-top of the rail
//    }
//
//    glEnd();  // End right handrail
//}
// Function to draw handrails along the escalator
void drawHandrails(float escalatorWidth, float escalatorHeight, float escalatorLength, Texture& handrailTexture) {
    handrailTexture.Use();
    glBegin(GL_QUADS);

    // Left handrail
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-escalatorWidth / 2, escalatorHeight, 0);  // Bottom-left
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-escalatorWidth / 2, escalatorHeight + 0.2f, 0);  // Top-left
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-escalatorWidth / 2, escalatorHeight + 0.2f, escalatorLength);  // Top-right
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-escalatorWidth / 2, escalatorHeight, escalatorLength);  // Bottom-right

    // Right handrail
    glTexCoord2f(0.0f, 0.0f); glVertex3f(escalatorWidth / 2, escalatorHeight, 0);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(escalatorWidth / 2, escalatorHeight + 0.2f, 0);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(escalatorWidth / 2, escalatorHeight + 0.2f, escalatorLength);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(escalatorWidth / 2, escalatorHeight, escalatorLength);

    glEnd();  // End drawing handrails
}


// Function to draw a single step
void drawStep(Step& step) {
    glBegin(GL_QUADS);
    // Top face
    glVertex3f(-step.width / 2, step.y, step.z);
    glVertex3f(step.width / 2, step.y, step.z);
    glVertex3f(step.width / 2, step.y, step.z - step.length);
    glVertex3f(-step.width / 2, step.y, step.z - step.length);

    // Front face
    glVertex3f(-step.width / 2, step.y - step.height, step.z);
    glVertex3f(step.width / 2, step.y - step.height, step.z);
    glVertex3f(step.width / 2, step.y, step.z);
    glVertex3f(-step.width / 2, step.y, step.z);

    glEnd();
}

// Function to update step positions
void updateSteps() {
    for (int i = 0; i < stepCount; ++i) {
        // Move the step upwards along y and z axes
        steps[i].y += 0.01f;
        steps[i].z -= 0.01f;

        // If the step reaches the top, reset its position to the bottom
        if (steps[i].y >= escalatorHeight) {
            steps[i].y = 0; // Reset to the bottom
            steps[i].z = escalatorLength; // Reset to the back of the escalator
        }
    }
}
// Function to handle adding new steps at the top and deleting the ones at the bottom
void addNewStepsAtTop(float stepWidth, float stepLength, float stepHeight, float escalatorLength, float escalatorHeight, int stepCount) {
    // Loop through all steps and check if any of them has reached the bottom
    for (int i = 0; i < stepCount; ++i) {
        // If a step reaches the bottom (Z < 0), translate it to the top of the escalator
        if (steps[i].z < 0) {
            // Translate the step to the top of the escalator (z = escalatorLength)
            steps[i].z = escalatorLength;

            // Update its height position (y) to the top of the escalator
            steps[i].y = escalatorHeight;
        }
        else {
            // Otherwise, move the step down (along Z axis)
            steps[i].y -= stepHeight;  // Move the step down by stepHeight
            steps[i].z -= stepLength;  // Move the step backwards (along Z axis)
        }
    }
}
void PrimitiveDrawer::drawSquareWithPole(float squareSize, float poleHeight, Texture& squareTexture, Texture& poleTexture) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // رسم العمود الداعم
        glEnable(GL_TEXTURE_2D);
        poleTexture.Use();
        glColor3f(0.4f, 0.4f, 0.4f); // لون رمادي للعمود

        // رسم العمود كأسطوانة
        GLUquadric* quadric = gluNewQuadric();
        gluQuadricTexture(quadric, GL_TRUE);

        glPushMatrix();
        {
            glRotated(90, 1, 0, 0); // تدوير العمود ليكون عموديًا
            glTranslatef(0.0f, -0.3f, 0.0f); // وضع العمود أسفل المربع
            gluCylinder(quadric, 0.2f, 0.2f, poleHeight, 20, 20); // رسم أسطوانة (عمود)
        }
        glPopMatrix();

        gluDeleteQuadric(quadric);

        // إيقاف نسيج العمود
        glDisable(GL_TEXTURE_2D);

        // رسم المربع
        glEnable(GL_TEXTURE_2D);
        squareTexture.Use();
        glColor3f(1.0f, 1.0f, 1.0f); // لون أبيض (لضمان عدم تأثر النسيج بالألوان)

        glBegin(GL_QUADS);
        {
            // الزاوية السفلية اليسرى
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-squareSize / 2, -squareSize / 2, 0.0f);

            // الزاوية السفلية اليمنى
            glTexCoord2f(1.0f, 0.0f); glVertex3f(squareSize / 2, -squareSize / 2, 0.0f);

            // الزاوية العلوية اليمنى
            glTexCoord2f(1.0f, 1.0f); glVertex3f(squareSize / 2, squareSize / 2, 0.0f);

            // الزاوية العلوية اليسرى
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-squareSize / 2, squareSize / 2, 0.0f);
        }
        glEnd();

        // إيقاف نسيج المربع
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix(); // استعادة المصفوفة
}

void PrimitiveDrawer::drawPool(float poolWidth, float poolLength, float poolDepth,
    float waterHeight, int waveCount, Texture& poolTexture, Texture& waterTexture) {
    float x = 0.0f; // Starting x position of the pool
    float y = 0.0f; // Starting y position of the pool
    float z = 0.0f; // Starting z position of the pool

    // Timing and movement calculation for water waves
    float totalMovement = glutGet(GLUT_ELAPSED_TIME) * 0.001f; // Time in seconds
    float waveOffset = fmod(totalMovement * 0.5f, 1.0f); // Wave movement offset (adjust speed as needed)

    // Bind pool texture for the pool walls and floor
    poolTexture.Use();

    // Draw the pool floor
    glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f); // White color for the pool floor

    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z); // Bottom-left corner
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + poolWidth, y, z); // Bottom-right corner
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + poolWidth, y, z + poolLength); // Top-right corner
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, z + poolLength); // Top-left corner
    glEnd();

    // Draw the pool walls
    glBegin(GL_QUADS);
    // Front wall
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + poolWidth, y, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + poolWidth, y + poolDepth, z);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + poolDepth, z);

    // Back wall
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z + poolLength);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + poolWidth, y, z + poolLength);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + poolWidth, y + poolDepth, z + poolLength);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + poolDepth, z + poolLength);

    // Left wall
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x, y, z + poolLength);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x, y + poolDepth, z + poolLength);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + poolDepth, z);

    // Right wall
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x + poolWidth, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + poolWidth, y, z + poolLength);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + poolWidth, y + poolDepth, z + poolLength);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x + poolWidth, y + poolDepth, z);
    glEnd();

    // Bind water texture for the water surface
    waterTexture.Use();

    // Draw the water surface with moving waves
    glBegin(GL_QUADS);
    glColor4f(0.0f, 0.5f, 1.0f, 0.5f); // Semi-transparent blue color for water

    for (int i = 0; i < waveCount; ++i) {
        float waveAmplitude = 0.1f; // Height of the waves
        float waveFrequency = 2.0f; // Frequency of the waves
        float wavePhase = waveOffset + i * 0.2f; // Phase shift for each wave

        // Calculate wave height using a sine function
        float waveHeight = waveAmplitude * sin(waveFrequency * (x + wavePhase));

        // Top-left vertex
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(x, y + waterHeight + waveHeight, z + i * (poolLength / waveCount));

        // Top-right vertex
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(x + poolWidth, y + waterHeight + waveHeight, z + i * (poolLength / waveCount));

        // Bottom-right vertex
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(x + poolWidth, y + waterHeight + waveHeight, z + (i + 1) * (poolLength / waveCount));

        // Bottom-left vertex
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(x, y + waterHeight + waveHeight, z + (i + 1) * (poolLength / waveCount));
    }
    glEnd();

    glFlush(); // Ensure all drawing commands are executed
}
void PrimitiveDrawer::drawRectAllTextureU(float l, float w, float h, float firstVertex[3],
    Texture& wallTexture, Texture& topTexture) {
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    // Activate wall texture for all sides except the top
    wallTexture.Use();

    glBegin(GL_QUADS);

    // Front face (with wall texture)
    glTexCoord2d(0, 0); glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0); glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 1); glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 1); glVertex3f(x, y + h, z);           // (x, y + h, z)

    // Back face (with wall texture)
    glTexCoord2d(0, 0); glVertex3f(x, y, z - w);           // (x, y, z - w)
    glTexCoord2d(1, 0); glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glTexCoord2d(1, 1); glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1); glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)

    // Bottom face (with wall texture)
    glTexCoord2d(0, 0); glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0); glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 1); glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glTexCoord2d(0, 1); glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face (with wall texture)
    glTexCoord2d(0, 0); glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 0); glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(1, 1); glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1); glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    // Left face (with wall texture)
    glTexCoord2d(0, 0); glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0); glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(1, 1); glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glTexCoord2d(0, 1); glVertex3f(x, y, z - w);           // (x, y, z - w)

    glEnd();

    // Now switch to the top texture
    topTexture.Use();

    // Top face (with top texture)
    glBegin(GL_QUADS);
    glTexCoord2d(0, 0); glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(1, 0); glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(1, 1); glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1); glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glEnd();

    glFlush();
}
void PrimitiveDrawer::drawShelvesOnWalls(PrimitiveDrawer& primitiveDrawer, Texture& shelfTexture, Texture& boxTexture) {
    // أبعاد الرفوف
    float shelfWidth = 4.0f;  // عرض الرف
    float shelfDepth = 0.5f;  // عمق الرف
    float shelfHeight = 0.2f; // ارتفاع الرف
    float spacing = 0.5f;     // المسافة بين الرفوف

    // أبعاد الصناديق
    float boxSize = 0.5f;     // حجم الصندوق (مكعب)

    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // نقل إلى مركز الغرفة
        glTranslatef(-8.0f, -3.0f, 0.0f);

        // الحائط الأمامي (الجدار الأمامي) - 6 رفوف فوق بعض
        glPushMatrix();
        {
            glTranslatef(0.0f, 0.0f, -13.0f); // نقل إلى الحائط الأمامي
            glRotatef(0.0f, 0.0f, 1.0f, 0.0f); // عدم تدوير (مواجهة للأمام)
            for (int i = 0; i < 6; i++) {
                glPushMatrix();
                {
                    glTranslatef(0.0f, i * (shelfHeight + spacing), 0.0f); // نقل كل رف لأعلى
                    primitiveDrawer.drawFancyShelves(shelfWidth, shelfDepth, shelfHeight, 1, spacing, shelfTexture);

                    // رسم 3 صناديق على الرف
                    drawBoxesOnShelf(shelfWidth, shelfDepth, shelfHeight, boxSize, boxTexture);
                }
                glPopMatrix();
            }
        }
        glPopMatrix();

        // الحائط الأيمن (الجدار الأيمن) - 6 رفوف فوق بعض و 3 رفوف بالعرض
        glPushMatrix();
        {
            glTranslatef(7.50f, 0.0f, 3.0f); // نقل إلى الحائط الأيمن
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f); // تدوير 90 درجة (مواجهة لليمين)
            for (int i = 0; i < 3; i++) {
                glPushMatrix();
                {
                    glTranslatef(i * (shelfWidth + spacing), 0.0f, 0.0f); // نقل كل مجموعة رفوف بالعرض
                    for (int j = 0; j < 6; j++) {
                        glPushMatrix();
                        {
                            glTranslatef(0.0f, j * (shelfHeight + spacing), 0.0f); // نقل كل رف لأعلى
                            primitiveDrawer.drawFancyShelves(shelfWidth, shelfDepth, shelfHeight, 1, spacing, shelfTexture);

                            // رسم 3 صناديق على الرف
                            drawBoxesOnShelf(shelfWidth, shelfDepth, shelfHeight, boxSize, boxTexture);
                        }
                        glPopMatrix();
                    }
                }
                glPopMatrix();
            }
        }
        glPopMatrix();

        // الحائط الأيسر (الجدار الأيسر) - 6 رفوف فوق بعض و 3 رفوف بالعرض
        glPushMatrix();
        {
            glTranslatef(-11.50f, 0.0f, -9.0f); // نقل إلى الحائط الأيسر
            glRotatef(-90.0f, 0.0f, 1.0f, 0.0f); // تدوير -90 درجة (مواجهة لليسار)
            for (int i = 0; i < 3; i++) {
                glPushMatrix();
                {
                    glTranslatef(i * (shelfWidth + spacing), 0.0f, 0.0f); // نقل كل مجموعة رفوف بالعرض
                    for (int j = 0; j < 6; j++) {
                        glPushMatrix();
                        {
                            glTranslatef(0.0f, j * (shelfHeight + spacing), 0.0f); // نقل كل رف لأعلى
                            primitiveDrawer.drawFancyShelves(shelfWidth, shelfDepth, shelfHeight, 1, spacing, shelfTexture);

                            // رسم 3 صناديق على الرف
                            drawBoxesOnShelf(shelfWidth, shelfDepth, shelfHeight, boxSize, boxTexture);
                        }
                        glPopMatrix();
                    }
                }
                glPopMatrix();
            }
        }
        glPopMatrix();
    }
    // استعادة المصفوفة السابقة
    glPopMatrix();
}

// دالة مساعدة لرسم 3 صناديق على الرف
void PrimitiveDrawer::drawBoxesOnShelf(float shelfWidth, float shelfDepth, float shelfHeight, float boxSize, Texture& boxTexture) {
    glEnable(GL_TEXTURE_2D);
    boxTexture.Use();
    glColor3f(1.0f, 1.0f, 1.0f); // لون أبيض (لضمان عدم تأثر النسيج بالألوان)

    // حساب المسافة بين الصناديق
    float boxSpacing = (shelfWidth - 3 * boxSize) / 4;


    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        {
            // وضع الصندوق على الرف
            glTranslatef(-shelfWidth / 2 + boxSpacing + i * (boxSize + boxSpacing), shelfHeight / 2 + boxSize / 2, 0.0f);

            // رسم الصندوق
            glBegin(GL_QUADS);
            {
                // الوجه الأمامي
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-boxSize / 2, -boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(boxSize / 2, -boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(boxSize / 2, boxSize / 2, boxSize / 2);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-boxSize / 2, boxSize / 2, boxSize / 2);

                // الوجه الخلفي
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-boxSize / 2, -boxSize / 2, -boxSize / 2);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(boxSize / 2, -boxSize / 2, -boxSize / 2);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(boxSize / 2, boxSize / 2, -boxSize / 2);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-boxSize / 2, boxSize / 2, -boxSize / 2);

                // الوجه الأيمن
                glTexCoord2f(0.0f, 0.0f); glVertex3f(boxSize / 2, -boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(boxSize / 2, -boxSize / 2, -boxSize / 2);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(boxSize / 2, boxSize / 2, -boxSize / 2);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(boxSize / 2, boxSize / 2, boxSize / 2);

                // الوجه الأيسر
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-boxSize / 2, -boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(-boxSize / 2, -boxSize / 2, -boxSize / 2);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(-boxSize / 2, boxSize / 2, -boxSize / 2);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-boxSize / 2, boxSize / 2, boxSize / 2);

                // الوجه العلوي
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-boxSize / 2, boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(boxSize / 2, boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(boxSize / 2, boxSize / 2, -boxSize / 2);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-boxSize / 2, boxSize / 2, -boxSize / 2);

                // الوجه السفلي
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-boxSize / 2, -boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(boxSize / 2, -boxSize / 2, boxSize / 2);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(boxSize / 2, -boxSize / 2, -boxSize / 2);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-boxSize / 2, -boxSize / 2, -boxSize / 2);
            }
            glEnd();
        }
        glPopMatrix();
    }

    glDisable(GL_TEXTURE_2D);
}

void PrimitiveDrawer::drawEscalator(float stepWidth, float stepLength, float stepHeight,

    float escalatorLength, float escalatorHeight, int stepCount,

    Texture& stepTexture, Texture& handrailTexture) {

    // Timing and movement calculation

    float totalMovement = glutGet(GLUT_ELAPSED_TIME) * 0.001f;

    float movementOffset = fmod(totalMovement * movementSpeed, stepLength);


    // Bind step texture

    stepTexture.Use();
    float first[3] = { 0.0f, -0.3f, 0.6f };
    glTranslated(0, 0, -1);

    drawRectPrism(4, 2.0, 0.5, first);
    glBegin(GL_QUADS);

    glColor3f(1.0, 1.0, 1.0);

    // Draw each step

    for (int i = 0; i < stepCount; ++i) {

        // Current step position

        float currentY = steps[i].y - movementOffset;

        float currentZ = steps[i].z - movementOffset;


        // Wrap around logic

        if (currentY <= 0) {

            currentY += escalatorHeight;

            currentZ += escalatorLength;

        }


        // Top face of the step

        glTexCoord2f(0.0f, 0.0f);

        glVertex3f(0, currentY, -currentZ);

        glTexCoord2f(1.0f, 0.0f);

        glVertex3f(stepWidth, currentY, -currentZ);

        glTexCoord2f(1.0f, 1.0f);

        glVertex3f(stepWidth, currentY, -(currentZ + stepLength));

        glTexCoord2f(0.0f, 1.0f);

        glVertex3f(0, currentY, -(currentZ + stepLength));


        // Front face of the step

        glVertex3f(0, currentY - stepHeight, -currentZ);

        glVertex3f(stepWidth, currentY - stepHeight, -currentZ);

        glVertex3f(stepWidth, currentY, -currentZ);

        glVertex3f(0, currentY, -currentZ);

    }


    glEnd();



}
void PrimitiveDrawer::drawUpwardEscalator(float stepWidth, float stepLength, float stepHeight,
    float escalatorLength, float escalatorHeight, int stepCount,
    Texture& stepTexture, Texture& handrailTexture) {

    // Timing and movement calculation
    float totalMovement = glutGet(GLUT_ELAPSED_TIME) * 0.001f;
    float movementOffset = fmod(totalMovement * movementSpeed, stepLength);

    // Bind step texture
    stepTexture.Use();
    float first[3] = { 0.0f, -0.3f, 0.6f };
    glTranslated(0,0,-0.5);
    drawRectPrism(4, 2.0, 0.5, first);
    glBegin(GL_QUADS);
    glColor3f(1.0, 1.0, 1.0);

    glVertex3f(0, steps[0].y + movementOffset , -steps[0].z + movementOffset);

    glVertex3f(stepWidth, steps[0].y + movementOffset, -steps[0].z + movementOffset);

    glVertex3f(stepWidth, steps[0].y + movementOffset, -steps[0].z + movementOffset);

    glVertex3f(0, steps[0].y + movementOffset, -steps[0].z + movementOffset);
    // Draw each step
    for (int i = 0; i < stepCount; ++i) {

        // Current step position (keeping upward movement)
        float currentY = steps[i].y + movementOffset;
        float currentZ = steps[i].z + movementOffset;

        // Wrap around logic (moving upward, so wrap as needed)
        if (currentY >= escalatorHeight) {
            currentY -= escalatorHeight;
            currentZ -= escalatorLength;
        }


        // Front face of the step (moving upward)

        glVertex3f(0, currentY - stepHeight, -currentZ);

        glVertex3f(stepWidth, currentY - stepHeight, -currentZ);

        glVertex3f(stepWidth, currentY, -currentZ);

        glVertex3f(0, currentY, -currentZ);
        // Top face of the step

        glTexCoord2f(0.0f, 0.0f);

        glVertex3f(0, currentY, -currentZ);

        glTexCoord2f(1.0f, 0.0f);

        glVertex3f(stepWidth, currentY, -currentZ);

        glTexCoord2f(1.0f, 1.0f);

        glVertex3f(stepWidth, currentY, -(currentZ + stepLength));

        glTexCoord2f(0.0f, 1.0f);

        glVertex3f(0, currentY, -(currentZ + stepLength));
    }

    glEnd();

}
void PrimitiveDrawer::drawLuxuryDisplayCabinet(float width, float height, float depth, Texture& frameTexture, float rotationAngle) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // تطبيق دوران على الخزانة
        //glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f); // تدوير حول المحور Y

        // تفعيل النسيج
        glEnable(GL_TEXTURE_2D);
        frameTexture.Use();
        glColor3f(1.0f, 0.84f, 0.0f); // لون ذهبي

        // الجدار الأيسر
        glBegin(GL_QUADS);
        {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, -depth / 2);
        }
        glEnd();

        // الجدار الأيمن
        glBegin(GL_QUADS);
        {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(width / 2, height, -depth / 2);
        }
        glEnd();

        // القاعدة العلوية
        glBegin(GL_QUADS);
        {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);
        }
        glEnd();

        // القاعدة السفلية
        glBegin(GL_QUADS);
        {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
        }
        glEnd();

        // رسم الأرفف باستخدام نفس النسيج (frameTexture)
        for (int i = 1; i <= 5; ++i) {
            float y = (height / 6) * i; // توزيع الرفوف بشكل متساوٍ
            glBegin(GL_QUADS);
            {
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.1f, y, -depth / 2 + 0.1f);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.1f, y, -depth / 2 + 0.1f);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.1f, y, depth / 2 - 0.1f);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.1f, y, depth / 2 - 0.1f);
            }
            glEnd();
        }

        // رسم تفاصيل جمالية (حواف ذهبية)
        glColor3f(1.0f, 0.84f, 0.0f); // لون ذهبي
        glLineWidth(3.0f); // زيادة سمك الحواف
        glBegin(GL_LINES);
        {
            // حواف الجدار الأيسر
            glVertex3f(-width / 2, 0.0f, -depth / 2);
            glVertex3f(-width / 2, height, -depth / 2);
            glVertex3f(-width / 2, height, -depth / 2);
            glVertex3f(-width / 2, height, depth / 2);
            glVertex3f(-width / 2, height, depth / 2);
            glVertex3f(-width / 2, 0.0f, depth / 2);

            // حواف الجدار الأيمن
            glVertex3f(width / 2, 0.0f, -depth / 2);
            glVertex3f(width / 2, height, -depth / 2);
            glVertex3f(width / 2, height, -depth / 2);
            glVertex3f(width / 2, height, depth / 2);
            glVertex3f(width / 2, height, depth / 2);
            glVertex3f(width / 2, 0.0f, depth / 2);

            // حواف القاعدة العلوية
            glVertex3f(-width / 2, height, -depth / 2);
            glVertex3f(width / 2, height, -depth / 2);
            glVertex3f(width / 2, height, -depth / 2);
            glVertex3f(width / 2, height, depth / 2);
            glVertex3f(width / 2, height, depth / 2);
            glVertex3f(-width / 2, height, depth / 2);


            // حواف القاعدة السفلية
            glVertex3f(-width / 2, 0.0f, -depth / 2);
            glVertex3f(width / 2, 0.0f, -depth / 2);
            glVertex3f(width / 2, 0.0f, -depth / 2);
            glVertex3f(width / 2, 0.0f, depth / 2);
            glVertex3f(width / 2, 0.0f, depth / 2);
            glVertex3f(-width / 2, 0.0f, depth / 2);
        }
        glEnd();

        // إيقاف النسيج
        glDisable(GL_TEXTURE_2D);
    }
    // استعادة المصفوفة السابقة
    glPopMatrix();
}// دالة لرسم الكعب
void PrimitiveDrawer::drawAccountingBox(float width, float height, float depth, Texture& outerTexture, Texture& innerTexture) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // تفعيل نسيج السطح الخارجي
        glEnable(GL_TEXTURE_2D);
        outerTexture.Use();
        glColor3f(0.55f, 0.27f, 0.07f); // لون خشبي (يمكن تعديله)

        // رسم السطح الخارجي للصندوق
        glBegin(GL_QUADS);
        {
            // الجدار الأمامي
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);

            // الجدار الخلفي
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, -depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, -depth / 2);

            // الجدران الجانبية (الأيسر والأيمن)
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, -depth / 2);

            glTexCoord2f(0.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(width / 2, height, -depth / 2);

            // القاعدة العلوية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);

            // القاعدة السفلية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
        }
        glEnd();

        // إيقاف نسيج السطح الخارجي
        glDisable(GL_TEXTURE_2D);

        // تفعيل نسيج السطح الداخلي
        glEnable(GL_TEXTURE_2D);
        innerTexture.Use();
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f); // لون السطح الداخلي (بدون شفافية)

        // رسم السطح الداخلي للصندوق
        glBegin(GL_QUADS);
        {
            // الجدار الأمامي الداخلي
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.1f, 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.1f, 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.1f, height - 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.1f, height - 0.1f, depth / 2 - 0.1f);

            // الجدار الخلفي الداخلي
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.1f, 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.1f, 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.1f, height - 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.1f, height - 0.1f, -depth / 2 + 0.1f);


            // الجدران الجانبية الداخلية (الأيسر والأيمن)
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.1f, 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(-width / 2 + 0.1f, 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(-width / 2 + 0.1f, height - 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.1f, height - 0.1f, -depth / 2 + 0.1f);

            glTexCoord2f(0.0f, 0.0f); glVertex3f(width / 2 - 0.1f, 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.1f, 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.1f, height - 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(width / 2 - 0.1f, height - 0.1f, -depth / 2 + 0.1f);

            // القاعدة العلوية الداخلية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.1f, height - 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.1f, height - 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.1f, height - 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.1f, height - 0.1f, depth / 2 - 0.1f);

            // القاعدة السفلية الداخلية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.1f, 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.1f, 0.1f, -depth / 2 + 0.1f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.1f, 0.1f, depth / 2 - 0.1f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.1f, 0.1f, depth / 2 - 0.1f);
        }
        glEnd();

        // إيقاف نسيج السطح الداخلي
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix(); // استعادة المصفوفة
}

void PrimitiveDrawer::drawPainting(float width, float height, float depth, Texture& frameTexture, Texture& imageTexture, float imageScale) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // تفعيل نسيج الإطار الخشبي
        glEnable(GL_TEXTURE_2D);
        frameTexture.Use();
        glColor3f(0.55f, 0.27f, 0.07f); // لون خشبي

        // رسم الإطار الخارجي
        glBegin(GL_QUADS);
        {
            // الجدار الخلفي
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, -depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, -depth / 2);

            // الجدران الجانبية (الأيسر والأيمن)
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, -depth / 2);

            glTexCoord2f(0.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(width / 2, height, -depth / 2);

            // القاعدة العلوية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);

            // القاعدة السفلية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
        }
        glEnd();

        // إيقاف نسيج الإطار
        glDisable(GL_TEXTURE_2D);

        // تفعيل نسيج الصورة
        glEnable(GL_TEXTURE_2D);
        imageTexture.Use();
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f); // لون الصورة (بدون شفافية)

        // رسم الصورة على سطح اللوحة
        glBegin(GL_QUADS);
        {
            // حساب الإحداثيات بناءً على حجم الصورة
            float imageWidth = width * imageScale;
            float imageHeight = height * imageScale;
            float offsetX = (width - imageWidth) / 2;
            float offsetY = (height - imageHeight) / 2;

            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + offsetX, offsetY, 0.01f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - offsetX, offsetY, 0.01f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - offsetX, height - offsetY, 0.01f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + offsetX, height - offsetY, 0.01f);
        }
        glEnd();

        // إيقاف نسيج الصورة
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix(); // استعادة المصفوفة
}

void PrimitiveDrawer::drawRectangularMirror(float width, float height, float depth, Texture& frameTexture, Texture& glassTexture, Texture& imageTexture) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // تفعيل نسيج الإطار الخشبي
        glEnable(GL_TEXTURE_2D);
        frameTexture.Use();
        glColor3f(0.55f, 0.27f, 0.07f); // لون خشبي

        // رسم الإطار الخارجي
        glBegin(GL_QUADS);
        {
            // الجدار الخلفي
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, -depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, -depth / 2);

            // الجدران الجانبية (الأيسر والأيمن)
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, -depth / 2);

            glTexCoord2f(0.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(width / 2, height, -depth / 2);

            // القاعدة العلوية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, height, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, height, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, height, depth / 2);

            // القاعدة السفلية
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2, 0.0f, -depth / 2);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2, 0.0f, depth / 2);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2, 0.0f, depth / 2);
        }
        glEnd();

        // إيقاف نسيج الإطار
        glDisable(GL_TEXTURE_2D);

        // تفعيل الخلط (Blending) للشفافية
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // تفعيل نسيج الزجاج
        glEnable(GL_TEXTURE_2D);
        glassTexture.Use();
        glColor4f(1.0f, 1.0f, 1.0f, 0.9f); // لون شفاف للزجاج (0.5 = 50% شفافية)

        // رسم لوح الزجاج
        glBegin(GL_QUADS);
        {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.05f, 0.05f, 0.0f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.05f, 0.05f, 0.0f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.05f, height - 0.05f, 0.0f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.05f, height - 0.05f, 0.0f);
        }
        glEnd();

        // إيقاف نسيج الزجاج
        glDisable(GL_TEXTURE_2D);

        // تفعيل نسيج الصورة
        glEnable(GL_TEXTURE_2D);
        imageTexture.Use();
        glColor4f(1.0f, 1.0f, 1.0f, 0.8f); // لون شفاف للصورة (0.8 = 80% شفافية)

        // رسم الصورة على سطح المرآة
        glBegin(GL_QUADS);
        {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-width / 2 + 0.05f, 0.05f, 0.01f); // إزاحة بسيطة لتجنب التداخل
            glTexCoord2f(1.0f, 0.0f); glVertex3f(width / 2 - 0.05f, 0.05f, 0.01f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(width / 2 - 0.05f, height - 0.05f, 0.01f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-width / 2 + 0.05f, height - 0.05f, 0.01f);
        }
        glEnd();

        // إيقاف نسيج الصورة
        glDisable(GL_TEXTURE_2D);

        // إيقاف الخلط (Blending)
        glDisable(GL_BLEND);
    }
    glPopMatrix(); // استعادة المصفوفة
}

void PrimitiveDrawer::drawCylinder(float x, float y, float z, float radius, float height, int segments, Texture& texture) {
    glEnable(GL_TEXTURE_2D);
    texture.Use();

    float angleStep = 2.0f * M_PI / segments;
    float halfHeight = height / 2.0f;

    // رسم الجوانب
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; ++i) {
        float angle = i * angleStep;
        float xOffset = radius * cos(angle);
        float zOffset = radius * sin(angle);

        glTexCoord2f((float)i / segments, 0.0f); glVertex3f(x + xOffset, y - halfHeight, z + zOffset);
        glTexCoord2f((float)i / segments, 1.0f); glVertex3f(x + xOffset, y + halfHeight, z + zOffset);
    }
    glEnd();

    // رسم القاعدة العلوية
    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(x, y + halfHeight, z); // مركز القاعدة العلوية
    for (int i = 0; i <= segments; ++i) {
        float angle = i * angleStep;
        float xOffset = radius * cos(angle);
        float zOffset = radius * sin(angle);
        glTexCoord2f(0.5f + 0.5f * cos(angle), 0.5f + 0.5f * sin(angle)); glVertex3f(x + xOffset, y + halfHeight, z + zOffset);
    }
    glEnd();

    // رسم القاعدة السفلية
    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(x, y - halfHeight, z); // مركز القاعدة السفلية
    for (int i = 0; i <= segments; ++i) {
        float angle = i * angleStep;
        float xOffset = radius * cos(angle);
        float zOffset = radius * sin(angle);
        glTexCoord2f(0.5f + 0.5f * cos(angle), 0.5f + 0.5f * sin(angle)); glVertex3f(x + xOffset, y - halfHeight, z + zOffset);
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void PrimitiveDrawer::drawClothesRack(float width, float height, float depth, Texture& woodTexture) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // تفعيل نسيج الخشب
        glEnable(GL_TEXTURE_2D);
        woodTexture.Use();
        glColor3f(0.55f, 0.27f, 0.07f); // لون خشبي

        // رسم العمود الخشبي الرأسي الأيسر
        drawCylinder(-width / 2 + 0.05f, 0.0f, 0.0f, 0.06f, height, 20, woodTexture);

        // رسم العمود الخشبي الرأسي الأيمن
        drawCylinder(width / 2 - 0.05f, 0.0f, 0.0f, 0.06f, height, 20, woodTexture);

        // رسم العمود الأفقي العلوي
        glPushMatrix();
        {
            glTranslatef(0.0f, height, 0.0f); // وضع العمود الأفقي عند قمة العمودين الرأسيين
            glRotatef(90.0f, 0.0f, 0.0f, 1.0f); // تدوير العمود الأفقي ليكون أفقيًا
            drawCylinder(-3.0f, 0.0f, 0.0f, 0.05f, width - 0.1f, 20, woodTexture);
        }
        glPopMatrix();

        // إيقاف نسيج الخشب
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix(); // استعادة المصفوفة
}

void PrimitiveDrawer::drawFancyShelves(float shelfWidth, float shelfDepth, float shelfHeight, int numShelves, float spacing, Texture& shelfTexture) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // تفعيل النسيج (Texture) الخاص بالرفوف
        glEnable(GL_TEXTURE_2D);
        shelfTexture.Use();

        // رسم كل رف
        for (int i = 0; i < numShelves; ++i) {
            // حفظ المصفوفة الحالية
            glPushMatrix();
            {
                // نقل الرف إلى موضعه (فوق الرف السابق)
                glTranslatef(0, i * (shelfHeight + spacing), 0);

                // رسم الجزء العلوي من الرف (سطح الرف)
                glBegin(GL_QUADS);
                {
                    glTexCoord2f(0.0f, 0.0f); glVertex3f(-shelfWidth / 2, 0, -shelfDepth / 2); // الزاوية السفلية اليسرى
                    glTexCoord2f(1.0f, 0.0f); glVertex3f(shelfWidth / 2, 0, -shelfDepth / 2);  // الزاوية السفلية اليمنى
                    glTexCoord2f(1.0f, 1.0f); glVertex3f(shelfWidth / 2, 0, shelfDepth / 2);   // الزاوية العلوية اليمنى
                    glTexCoord2f(0.0f, 1.0f); glVertex3f(-shelfWidth / 2, 0, shelfDepth / 2);  // الزاوية العلوية اليسرى
                }
                glEnd();

                // رسم حواف الرف (ذهبية)
                glColor3f(1.0f, 0.84f, 0.0f); // لون ذهبي
                glLineWidth(3.0f); // زيادة سمك الحواف
                glBegin(GL_LINE_LOOP);
                {
                    glVertex3f(-shelfWidth / 2, 0, -shelfDepth / 2); // الزاوية السفلية اليسرى
                    glVertex3f(shelfWidth / 2, 0, -shelfDepth / 2);  // الزاوية السفلية اليمنى
                    glVertex3f(shelfWidth / 2, 0, shelfDepth / 2);   // الزاوية العلوية اليمنى
                    glVertex3f(-shelfWidth / 2, 0, shelfDepth / 2);  // الزاوية العلوية اليسرى
                }
                glEnd();

                // رسم الأرجل الجانبية للرف (إذا لزم الأمر)
                glColor3f(0.5f, 0.35f, 0.05f); // لون خشبي
                glBegin(GL_QUADS);
                {
                    // الرجل الأمامية اليسرى
                    glVertex3f(-shelfWidth / 2, -shelfHeight, -shelfDepth / 2);
                    glVertex3f(-shelfWidth / 2 + 0.1f, -shelfHeight, -shelfDepth / 2);
                    glVertex3f(-shelfWidth / 2 + 0.1f, 0, -shelfDepth / 2);
                    glVertex3f(-shelfWidth / 2, 0, -shelfDepth / 2);

                    // الرجل الأمامية اليمنى
                    glVertex3f(shelfWidth / 2 - 0.1f, -shelfHeight, -shelfDepth / 2);
                    glVertex3f(shelfWidth / 2, -shelfHeight, -shelfDepth / 2);
                    glVertex3f(shelfWidth / 2, 0, -shelfDepth / 2);
                    glVertex3f(shelfWidth / 2 - 0.1f, 0, -shelfDepth / 2);

                    // الرجل الخلفية اليسرى
                    glVertex3f(-shelfWidth / 2, -shelfHeight, shelfDepth / 2);
                    glVertex3f(-shelfWidth / 2 + 0.1f, -shelfHeight, shelfDepth / 2);
                    glVertex3f(-shelfWidth / 2 + 0.1f, 0, shelfDepth / 2);
                    glVertex3f(-shelfWidth / 2, 0, shelfDepth / 2);

                    // الرجل الخلفية اليمنى
                    glVertex3f(shelfWidth / 2 - 0.1f, -shelfHeight, shelfDepth / 2);
                    glVertex3f(shelfWidth / 2, -shelfHeight, shelfDepth / 2);
                    glVertex3f(shelfWidth / 2, 0, shelfDepth / 2);
                    glVertex3f(shelfWidth / 2 - 0.1f, 0, shelfDepth / 2);
                }
                glEnd();
            }
            // استعادة المصفوفة السابقة
            glPopMatrix();
        }
    }
    // استعادة المصفوفة السابقة
    glPopMatrix();

    // إيقاف النسيج
    glDisable(GL_TEXTURE_2D);
}

void PrimitiveDrawer::drawShelvesOnWalls(PrimitiveDrawer& primitiveDrawer, Texture& shelfTexture) {
    // أبعاد الرفوف
    float shelfWidth = 4.0f;  // عرض الرف
    float shelfDepth = 0.5f;  // عمق الرف
    float shelfHeight = 0.2f; // ارتفاع الرف
    float spacing = 0.5f;     // المسافة بين الرفوف

    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // نقل إلى مركز الغرفة
        glTranslatef(-8.0f, -3.0f, 0.0f);

        // الحائط الأمامي (الجدار الأمامي) - 6 رفوف فوق بعض
        glPushMatrix();
        {
            glTranslatef(0.0f, 0.0f, -13.0f); // نقل إلى الحائط الأمامي
            glRotatef(0.0f, 0.0f, 1.0f, 0.0f); // عدم تدوير (مواجهة للأمام)
            primitiveDrawer.drawFancyShelves(shelfWidth, shelfDepth, shelfHeight, 6, spacing, shelfTexture);
        }
        glPopMatrix();

        // الحائط الأيمن (الجدار الأيمن) - 6 رفوف فوق بعض و 3 رفوف بالعرض
        glPushMatrix();
        {
            glTranslatef(7.50f, 0.0f, 3.0f); // نقل إلى الحائط الأيمن
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f); // تدوير 90 درجة (مواجهة لليمين)
            for (int i = 0; i < 3; i++) {
                glPushMatrix();
                {
                    glTranslatef(i * (shelfWidth + spacing), 0.0f, 0.0f); // نقل كل مجموعة رفوف بالعرض
                    primitiveDrawer.drawFancyShelves(shelfWidth, shelfDepth, shelfHeight, 6, spacing, shelfTexture);
                }
                glPopMatrix();
            }
        }
        glPopMatrix();

        // الحائط الأيسر (الجدار الأيسر) - 6 رفوف فوق بعض و 3 رفوف بالعرض
        glPushMatrix();
        {
            glTranslatef(-11.50f, 0.0f, -9.0f); // نقل إلى الحائط الأيسر
            glRotatef(-90.0f, 0.0f, 1.0f, 0.0f); // تدوير -90 درجة (مواجهة لليسار)
            for (int i = 0; i < 3; i++) {
                glPushMatrix();
                {
                    glTranslatef(i * (shelfWidth + spacing), 0.0f, 0.0f); // نقل كل مجموعة رفوف بالعرض
                    primitiveDrawer.drawFancyShelves(shelfWidth, shelfDepth, shelfHeight, 6, spacing, shelfTexture);
                }
                glPopMatrix();
            }
        }
        glPopMatrix();
    }
    // استعادة المصفوفة السابقة
    glPopMatrix();
}

void PrimitiveDrawer::drawChandelier(float chandelierRadius, float chandelierHeight, Texture& chandelierTexture) {
    // حفظ المصفوفة الحالية
    glPushMatrix();
    {
        // نقل الثريا إلى الموقع المطلوب (السقف)
        glTranslated(0, chandelierHeight / 2, 0); // يتم وضع الثريا على السقف (نصف الارتفاع)

        // رسم الخيط أو السلسة المعلقة (ذهبية)
        glColor3f(1.0f, 0.84f, 0.0f); // لون ذهبي (RGB: 1.0, 0.84, 0.0)
        glLineWidth(2.0f); // زيادة سمك السلسة
        glBegin(GL_LINES);
        glVertex3f(0, 0.5f, 0); // بداية الخيط (أعلى السقف) - نصف الارتفاع
        glVertex3f(0, 0, 0); // نهاية الخيط (أعلى الثريا)
        glEnd();

        // تفعيل النسيج (Texture) الخاص بالثريا
        chandelierTexture.Use();

        // رسم الطبقة العلوية للثريا (قرص دائري)
        glBegin(GL_POLYGON);
        for (int i = 0; i < 360; i += 10) {
            float angle = i * M_PI / 180.0f;
            float x = cos(angle) * (chandelierRadius / 2); // نصف القطر
            float z = sin(angle) * (chandelierRadius / 2); // نصف القطر
            glTexCoord2f((cos(angle) + 1) / 2, (sin(angle) + 1) / 2);
            glVertex3f(x, 0, z);
        }
        glEnd();

        // رسم الطبقات المتدلية للثريا والأضواء الخاصة بكل طبقة
        for (int layer = 1; layer <= 3; ++layer) {
            float layerRadius = (chandelierRadius / 2) * (1.0f - layer * 0.2f); // تقليل نصف القطر مع كل طبقة
            float layerHeight = -layer * 0.25f; // ارتفاع كل طبقة (نصف الارتفاع)

            // رسم الطبقة المتدلية
            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= 360; i += 10) {
                float angle = i * M_PI / 180.0f;
                float x = cos(angle) * layerRadius;
                float z = sin(angle) * layerRadius;

                glTexCoord2f(i / 360.0f, 0.0f); glVertex3f(x, layerHeight, z);
                glTexCoord2f(i / 360.0f, 1.0f); glVertex3f(x, layerHeight - 0.15f, z); // نصف الارتفاع
            }
            glEnd();

            // رسم الأضواء الجانبية (4 أضواء لكل طبقة)
            for (int i = 0; i < 360; i += 90) { // 4 أضواء (كل 90 درجة)
                float angle = i * M_PI / 180.0f;
                float x = cos(angle) * layerRadius;
                float z = sin(angle) * layerRadius;

                glBegin(GL_LINES);
                glVertex3f(x, layerHeight - 0.15f, z); // بداية الضوء (أسفل الطبقة) - نصف الارتفاع
                glVertex3f(x, layerHeight - 0.75f, z); // نهاية الضوء (أسفل الضوء) - نصف الارتفاع
                glEnd();
            }
        }

        // رسم الخيط المتدلي من منتصف الثريا
        glColor3f(1.0f, 0.84f, 0.0f); // لون ذهبي للخيط
        glBegin(GL_LINES);
        glVertex3f(0, 0, 0); // بداية الخيط (أعلى الثريا)
        glVertex3f(0, -1.5f, 0); // نهاية الخيط (أسفل الخيط) - نصف الارتفاع
        glEnd();

        // رسم المصباح (كرة) في نهاية الخيط
        glColor3f(1.0f, 1.0f, 0.0f); // لون أصفر للمصباح
        glPushMatrix();
        {
            glTranslated(0, -1.5f, 0); // نقل إلى نهاية الخيط
            glutSolidSphere(0.2, 10, 10); // رسم الكرة (المصباح)

            // تدوير الضوء ليكون موجهًا للأسفل
            // glRotatef(180, 1.0f, 0.0f, 0.0f); // تدوير 180 درجة حول المحور X

            // تعديل موضع الضوء ليكون عند مركز الكرة
            // GLfloat lightPosition1[] = { 0.0f, -1.5f, 0.0f, 1.0f }; // موقع الضوء (مركز الكرة)
             //glLightfv(GL_LIGHT1, GL_POSITION, lightPosition1);

            // توجيه الضوء للأسفل
             //GLfloat lightDirection1[] = { 0.0f, -1.0f, 0.0f }; // اتجاه الضوء (لأسفل)
             //glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, lightDirection1);

            // جعل الضوء موضعيًا (Spotlight)
 //glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 30.0f); // زاوية الشعاع (30 درجة)
            // glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 2.0f); // تركيز الشعاع


            // إذا كانت الثريا مفعلة، قم بتفعيل الضوء
            // if (isLightOn) {
                // glEnable(GL_LIGHT1);
            // }
           // v else {
             //    glDisable(GL_LIGHT1);
            //}
        }
        glPopMatrix();
    }
    // استعادة المصفوفة السابقة
    glPopMatrix();
}

//=====================================================================================================================================
//=====================================================================================================================================
//===================================================== QUSAY FUNCTION ================================================================
//=====================================================================================================================================
//=====================================================================================================================================
void PrimitiveDrawer::drawRectAllTexture(float l, float w, float h, float firstVertex[3], Texture& wallTexture) {
    wallTexture.Use();

    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    glBegin(GL_QUADS);

    // Front face
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 1);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(0, 1);
    glVertex3f(x, y + h, z);           // (x, y + h, z)

    // Back face
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z - w);           // (x, y, z - w)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glTexCoord2d(1, 1);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)

    // Top face
    glTexCoord2d(0, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)

    // Bottom face
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 1);
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    // Right face
    glTexCoord2d(0, 0);
    glVertex3f(x + l, y, z);           // (x + l, y, z)
    glTexCoord2d(1, 0);
    glVertex3f(x + l, y + h, z);       // (x + l, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3f(x + l, y + h, z - w);   // (x + l, y + h, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x + l, y, z - w);       // (x + l, y, z - w)

    // Left face
    glTexCoord2d(0, 0);
    glVertex3f(x, y, z);               // (x, y, z)
    glTexCoord2d(1, 0);
    glVertex3f(x, y + h, z);           // (x, y + h, z)
    glTexCoord2d(1, 1);
    glVertex3f(x, y + h, z - w);       // (x, y + h, z - w)
    glTexCoord2d(0, 1);
    glVertex3f(x, y, z - w);           // (x, y, z - w)

    glEnd();
    glFlush();
}

void PrimitiveDrawer::drawOpenLaptop(float screenWidth, float screenHeight, float screenThickness,
    float keyboardWidth, float keyboardHeight, float keyboardThickness,
    float hingeWidth, float hingeHeight, float hingeThickness,
    float firstVertex[3],
    Texture& screenTexture, Texture& keyboardTexture, Texture& hingeTexture)
{
    float x = firstVertex[0];
    float y = firstVertex[1];
    float z = firstVertex[2];

    // Draw the keyboard base
    float keyboardFirstVertex[3] = { x, y, z };
    drawRectAllTexture(keyboardWidth, keyboardThickness, keyboardHeight, keyboardFirstVertex, keyboardTexture);

    // Draw the hinge (connecting screen and keyboard)
    float hingeFirstVertex[3] = { x + (keyboardWidth - hingeWidth) / 2, y + keyboardHeight, z };
    drawRectAllTexture(hingeWidth, hingeThickness, hingeHeight, hingeFirstVertex, hingeTexture);

    // Draw the screen (tilted at 120 degrees)
    glPushMatrix(); // Save the current transformation matrix

    // Move to the hinge position
    glTranslatef(x + keyboardWidth / 2, y + keyboardHeight + hingeHeight / 2, z);

    // Rotate the screen around the X-axis to tilt it
    glRotatef(120.0f, 1.0f, 0.0f, 0.0f);

    // Move the screen back to its correct position
    glTranslatef(-screenWidth / 2, -screenHeight / 2, 0.0f);

    // Draw the screen
    float screenFirstVertex[3] = { 0.0f, 0.0f, 0.0f };
    drawRectAllTexture(screenWidth, screenThickness, screenHeight, screenFirstVertex, screenTexture);

    glPopMatrix(); // Restore the transformation matrix
}


void PrimitiveDrawer::drawSofa(float position[3], Texture& texture1, Texture& texture2, Texture& texture3) {
    float x = position[0];
    float y = position[1];
    float z = position[2];

    // Draw the first stand (inCenterStand2)
    float inCenterStand2[] = { x, y, z };
    drawRectAllTexture(2.5, 0.40, 2.0, inCenterStand2, texture1);

    // Draw the second stand (inCenterStand3)
    float inCenterStand3[] = { x, y, z - 6.0f }; // Adjusted Z position
    drawRectAllTexture(2.5, 0.40, 2.0, inCenterStand3, texture1);

    // Draw the third stand (inCenterStand4)
    float inCenterStand4[] = { x + 2.0f, y, z - 0.4f }; // Adjusted X and Z positions
    drawRectAllTexture(0.5, 5.6, 3, inCenterStand4, texture2);

    // Draw the fourth stand (inCenterStand5)
    float inCenterStand5[] = { x, y, z - 0.4f }; // Adjusted Z position
    drawRectAllTexture(2, 5.6, 1.3, inCenterStand5, texture3);
}



void PrimitiveDrawer::drawTableWithPs4(float baseVertex[3], Texture& ps41Texture, Texture& ps4Texture) {
    // Calculate the positions relative to the base vertex
    float tableVertex[] = { baseVertex[0], baseVertex[1], baseVertex[2] };  // Table base
    float ps4TopVertex[] = { baseVertex[0] + 0.5f, baseVertex[1] + 0.1f, baseVertex[2] - 0.9f };  // PS4 top
    float ps4BottomVertex[] = { baseVertex[0] + 0.45f, baseVertex[1] + 0.19f, baseVertex[2] - 0.9f };  // PS4 bottom

    // Draw the table
    drawTable(2.0f, 3.0f, 0.1f, 0.2f, 1.0f, 0.0f, 0.0f, tableVertex);

    // Draw the PS4 top
    drawRectAllTexture(1.05f, 1.2f, 0.09f, ps4TopVertex, ps41Texture);

    // Draw the PS4 bottom
    drawRectAllTexture(1.05f, 1.2f, 0.09f, ps4BottomVertex, ps4Texture);
}


void PrimitiveDrawer::drawTV(float basePosition[3], Texture& frameTexture, Texture& screenTexture) {
    // Calculate positions relative to the base position


    float framePosition[] = { basePosition[0], basePosition[1], basePosition[2] };  // Frame position
    float screenPosition[] = { basePosition[0] + 0.3f, basePosition[1] + 0.2f, basePosition[2] - 0.2f };  // Screen position

    // Draw the TV frame
    drawRectAllTexture(0.3f, 7.2f, 4.0f, framePosition, frameTexture);

    // Draw the TV screen
    drawRectAllTexture(0.01f, 6.8f, 3.6f, screenPosition, screenTexture);
}

void PrimitiveDrawer::drawLaptop(float basePosition[3], float rotateAngle, Texture& baseTexture, Texture& screenTexture, Texture& keyboardTexture) {
    // Calculate positions relative to the base position
    float basePositionAdjusted[] = { basePosition[0], basePosition[1], basePosition[2] };       // Base position
    float hingePosition[] = { basePosition[0], basePosition[1] + 0.16f, basePosition[2] };      // Hinge position
    float keyboardPosition[] = { basePosition[0] + 0.1f, basePosition[1] + 0.16f, basePosition[2] - 0.4f }; // Keyboard
    float screenPosition[] = { basePosition[0] + 0.1f, basePosition[1] + 0.28f, basePosition[2] - 0.17f };  // Screen

    glPushMatrix(); // Save the current transformation state
    glTranslatef(basePosition[0], basePosition[1], basePosition[2]); // Move to base position
    glRotatef(rotateAngle, 0.0f, 1.0f, 0.0f); // Rotate around the Y-axis
    glTranslatef(-basePosition[0], -basePosition[1], -basePosition[2]); // Undo translation

    // Draw the laptop base
    drawRectAllTexture(2.5f, 1.6f, 0.16f, basePositionAdjusted, baseTexture);

    // Draw the hinge
    drawRectAllTexture(2.5f, 0.16f, 1.6f, hingePosition, baseTexture);

    // Draw the keyboard area
    drawRectAllTexture(2.3f, 0.9f, 0.01f, keyboardPosition, keyboardTexture);

    // Draw the screen
    drawRectAllTexture(2.3f, 0.001f, 1.35f, screenPosition, screenTexture);

    glPopMatrix(); // Restore the transformation state
}

// متوازي المستطيلات
void PrimitiveDrawer::drawParallelepiped(float x, float y, float z, float width, float height, float depth, Texture& texture) {
    texture.Use(); // استخدام النقش
    glBegin(GL_QUADS);

    // الوجه الأمامي
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z );
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + width , y, z );
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + width , y + height, z );
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x , y + height, z );

    // الوجه الخلفي
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z - depth);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + width, y, z - depth);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + width, y + height, z - depth);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + height, z - depth);

    // الوجه العلوي
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y + height, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + width, y + height, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + width, y + height, z - depth);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + height, z - depth);

    // الوجه السفلي
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + width, y, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + width, y, z - depth);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y, z - depth);

    // الجانب الأيسر
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x, y, z - depth);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x, y + height, z - depth);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x, y + height, z);

    // الجانب الأيمن
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x + width, y, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + width, y, z - depth);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + width, y + height, z - depth);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x + width, y + height, z);

    glEnd();
}

void PrimitiveDrawer::drawBooksOnShelf(float x, float y, float z, float shelfWidth, float shelfHeight, float shelfDepth, int numBooks, Texture& bookTexture) {
    float bookWidth = shelfWidth / numBooks * 0.8f;
    float gap = (shelfWidth - (bookWidth * numBooks)) / (numBooks + 1);
    float bookHeight = shelfHeight * 0.8f;
    float bookDepth = -shelfDepth;

    bookTexture.Use();

    for (int i = 0; i < numBooks; i++) {
        float bookX = x + gap + i * (bookWidth + gap); // تحديد موقع الكتاب
        drawParallelepiped(bookX, y, z, bookWidth, bookHeight, bookDepth, bookTexture);
    }
}
// Draw an Open Shelf Cabinet 
void PrimitiveDrawer::drawOpenShelfCabinet(float width, float height, float depth, float thickness, float position[3], int numShelves, Texture& wallTexture, Texture& shelfTexture, Texture bookTextures[]) {
    float x = position[0];
    float y = position[1];
    float z = position[2];

    wallTexture.Use();

    drawParallelepiped(x - thickness, y, z, thickness, height, depth, wallTexture); // Left Side
    drawParallelepiped(x + width, y, z, thickness, height, depth, wallTexture); // Right Side 
    drawParallelepiped(x, y, z - depth, width, height, thickness, wallTexture);
    drawParallelepiped(x, y, z, width, thickness, depth, wallTexture);        // Base of Cabinate
    drawParallelepiped(x, y + height - thickness, z, width, thickness, depth, wallTexture); // Roof of Cabinate


    shelfTexture.Use();

    // Shelves
    float shelfHeight = height / (numShelves + 1.2); //Space Between Shelves
    for (int i = 0; i <= numShelves; i++) {
        float currentY = y + (i * shelfHeight);
        drawParallelepiped(x, currentY, z, width, thickness, depth, shelfTexture);
        drawBooksOnShelf(x, currentY + thickness, z - depth + (depth * 0.05f), width, shelfHeight * 0.8f, depth * 0.6f, 70, bookTextures[i]);
    }
}
void PrimitiveDrawer::drawRoundRug3D(float center[3], float radius, float thickness, int segments, Texture& topTexture, Texture& sideTexture) {
    float x = center[0];
    float y = center[1];
    float z = center[2];
    // رسم سطح السجادة العلوي
    topTexture.Use();
    glBegin(GL_TRIANGLE_FAN);

    // مركز السطح العلوي
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(x, y + thickness, z);

    // نقاط محيط السطح العلوي
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.14 * i / segments;
        float dx = radius * cos(angle);
        float dz = radius * sin(angle);

        glTexCoord2f(0.5f + 0.5f * cos(angle), 0.5f + 0.5f * sin(angle));
        glVertex3f(x + dx, y + thickness, z - dz);
    }
    glEnd();

    // رسم السطح السفلي
    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(x, y, z);

    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.14 * i / segments;
        float dx = radius * cos(angle);
        float dz = radius * sin(angle);

        glTexCoord2f(0.5f + 0.5f * cos(angle), 0.5f + 0.5f * sin(angle));
        glVertex3f(x + dx, y, z - dz);
    }
    glEnd();

    // رسم الجوانب بين السطحين
    sideTexture.Use();
    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.14 * i / segments;
        float dx = radius * cos(angle);
        float dz = radius * sin(angle);

        glTexCoord2f((float)i / segments, 0.0f);
        glVertex3f(x + dx, y, z - dz);

        glTexCoord2f((float)i / segments, 1.0f);
        glVertex3f(x + dx, y + thickness, z - dz);
    }
    glEnd();
}
void PrimitiveDrawer::drawWallPanels(float position[3], float roomWidth, float roomHeight, float roomDepth, float thickness, float panelWidth, float panelHeight, Texture& panelTexture) {
    panelTexture.Use();
    float x = position[0];
    float y = position[1];
    float z = position[2];
    float panelSpacing = 0.0f; //Space Between every Panel

    // Front Side
   /* for (float currentX = x; currentX < roomWidth; currentX += panelWidth + panelSpacing) {
        drawParallelepiped(currentX, 0, 0.1f, panelWidth, panelHeight, thickness, panelTexture);
    }*/

    //Back Side
    for (float currentX = x; currentX + panelWidth <= x + roomWidth; currentX += panelWidth + panelSpacing) {
        drawParallelepiped(currentX, y, z - roomDepth + thickness, panelWidth, panelHeight, thickness, panelTexture);
    }

    // Left Side
    for (float currentZ = z; currentZ - panelWidth >= z - roomDepth; currentZ -= panelWidth + panelSpacing) {
        drawParallelepiped(x, y, currentZ, thickness, panelHeight, panelWidth, panelTexture);
    }

    // Right Side
    for (float currentZ = z; currentZ - panelWidth >= z - roomDepth; currentZ -= panelWidth + panelSpacing) {
        drawParallelepiped(x + roomWidth - thickness, y, currentZ, thickness, panelHeight, panelWidth, panelTexture);
    }
}
//void PrimitiveDrawer::drawRoomWithWallPanels(float roomDepth,float roomWidth, float roomHeight, float position[3], float panelWidth, float panelHeight, float panelThickness, Texture& panelTexture) {
//    float x = position[0];
//    float y = position[1];
//    float z = position[2];
//
//    // رسم الألواح على الجدار الأمامي
//    for (float currentX = x; currentX < x + roomWidth; currentX += panelWidth) {
//        drawWallPanels(z, currentX, y, panelThickness, panelWidth, panelHeight, panelTexture);
//    }
//
//    // رسم الألواح على الجدار الخلفي
//    for (float currentX = x; currentX < x + roomWidth; currentX += panelWidth) {
//        drawWallPanels(z - roomDepth, currentX, y, panelThickness, panelWidth, panelHeight,  panelTexture);
//    }
//
//    // رسم الألواح على الجدار الأيسر
//    for (float currentZ = z - roomDepth; currentZ < z; currentZ += panelWidth) {
//        drawWallPanels(currentZ, x, y, panelThickness, panelWidth, panelHeight, panelTexture);
//    }
//
//    // رسم الألواح على الجدار الأيمن
//    for (float currentZ = z - roomDepth; currentZ < z; currentZ += panelWidth) {
//        drawWallPanels(currentZ, x + roomWidth, y, panelThickness, panelWidth, panelHeight, panelTexture);
//    }
//}
void PrimitiveDrawer::drawPiano(float pianoPosition[], float width, float height, float depth,
    Texture& bodyTexture, Texture& whiteKeyTexture,
    Texture& blackKeyTexture, Texture& barTexture, float rotationAngleY) {
    float x = pianoPosition[0];
    float y = pianoPosition[1];
    float z = pianoPosition[2];

    glPushMatrix();
    // نقل المحور إلى مركز البيانو وتطبيق الدوران حول المحور Y
    glTranslated(x + width / 2.0f, y, z - depth / 2.0f);
    glRotated(rotationAngleY, 0, 1, 0);
    glTranslated(-(x + width / 2.0f), -y, -(z - depth / 2.0f));

    // 1. الهيكل الرئيسي (الجسم)
    bodyTexture.Use();
    drawParallelepiped(x, y, z, width, height, depth, bodyTexture);

    // 2. القطعة المستقيمة الأفقية
    float barHeight = 0.1f;
    float barDepth = 0.4f; // سماكة القطعة
    float barOffsetZ = depth * 1.34f; // إزاحة للخارج
    barTexture.Use();
    drawParallelepiped(x, y + height * 0.4f, z - depth + barOffsetZ, width, barHeight, barDepth, barTexture);

    // 3. لوحة المفاتيح
    float keyHeight = 0.1f; // سماكة المفاتيح
    float keyDepth = 0.3f * depth;
    float whiteKeyWidth = width / 52.0f; // 52 مفتاح أبيض
    float keyOffsetZ = depth * 1.34f; // إزاحة المفاتيح للخارج

    // المفاتيح البيضاء
    whiteKeyTexture.Use();
    for (int i = 0; i < 52; i++) {
        float keyX = x + i * whiteKeyWidth;
        drawParallelepiped(keyX, y + height * 0.42f, z - depth + keyOffsetZ, whiteKeyWidth, keyHeight, keyDepth, whiteKeyTexture);
    }

    // المفاتيح السوداء
    float blackKeyWidth = whiteKeyWidth * 0.6f;
    float blackKeyHeight = keyHeight * 1.5f;
    float blackKeyDepth = keyDepth * 0.6f;
    blackKeyTexture.Use();
    for (int i = 0; i < 52; i++) {
        if (i % 7 != 2 && i % 7 != 6) { // توزيع المفاتيح السوداء
            float keyX = x + (i + 0.7f) * whiteKeyWidth;
            drawParallelepiped(keyX, y + height * 0.42f, z - depth + keyOffsetZ - blackKeyDepth * 0.5f, blackKeyWidth, blackKeyHeight, blackKeyDepth, blackKeyTexture);
        }
    }

    glPopMatrix();
}
void PrimitiveDrawer::drawPianoChair(float chairPosition[], float width, float height, float depth,
    Texture& seatTexture, Texture& legTexture, float rotationAngleY) {
    float x = chairPosition[0];
    float y = chairPosition[1];
    float z = chairPosition[2];

    glPushMatrix();
    // نقل المحور إلى مركز الكرسي وتطبيق الدوران حول المحور Y
    glTranslated(x + width / 2.0f, y, z - depth / 2.0f);
    glRotated(rotationAngleY, 0, 1, 0);
    glTranslated(-(x + width / 2.0f), -y, -(z - depth / 2.0f));

    // 1. رسم قاعدة الكرسي (المقعد)
    float seatHeight = 0.2f; // سماكة المقعد
    seatTexture.Use();
    drawParallelepiped(x, y + height - seatHeight, z, width, seatHeight, depth, seatTexture);

    // 2. رسم الأرجل الأربعة
    float legWidth = width * 0.1f; // عرض الرجل
    float legDepth = depth * 0.1f; // عمق الرجل
    float legHeight = height - seatHeight; // ارتفاع الرجل
    legTexture.Use();

    // الرجل الأمامية اليسرى
    drawParallelepiped(x, y, z, legWidth, legHeight, legDepth, legTexture);

    // الرجل الأمامية اليمنى
    drawParallelepiped(x + width - legWidth, y, z, legWidth, legHeight, legDepth, legTexture);

    // الرجل الخلفية اليسرى
    drawParallelepiped(x, y, z - depth + legDepth, legWidth, legHeight, legDepth, legTexture);

    // الرجل الخلفية اليمنى
    drawParallelepiped(x + width - legWidth, y, z - depth + legDepth, legWidth, legHeight, legDepth, legTexture);

    glPopMatrix();
}


//// Function to draw handrails on the sides of the escalator
//void PrimitiveDrawer::drawHandrails(float stepWidth, float escalatorHeight, float escalatorLength, Texture& handrailTexture) {
//    // Bind the handrail texture
//    handrailTexture.Use();
//
//    // Draw the handrails along the sides of the escalator
//    glBegin(GL_QUADS);
//
//    // Left handrail (left side of the escalator)
//    glTexCoord2f(0.0f, 0.0f);
//    glVertex3f(-stepWidth / 2, 0, 0);
//    glTexCoord2f(1.0f, 0.0f);
//    glVertex3f(-stepWidth / 2, escalatorHeight, 0);
//    glTexCoord2f(1.0f, 1.0f);
//    glVertex3f(-stepWidth / 2, escalatorHeight, escalatorLength);
//    glTexCoord2f(0.0f, 1.0f);
//    glVertex3f(-stepWidth / 2, 0, escalatorLength);
//
//    // Right handrail (right side of the escalator)
//    glTexCoord2f(0.0f, 0.0f);
//    glVertex3f(stepWidth / 2, 0, 0);
//    glTexCoord2f(1.0f, 0.0f);
//    glVertex3f(stepWidth / 2, escalatorHeight, 0);
//    glTexCoord2f(1.0f, 1.0f);
//    glVertex3f(stepWidth / 2, escalatorHeight, escalatorLength);
//    glTexCoord2f(0.0f, 1.0f);
//    glVertex3f(stepWidth / 2, 0, escalatorLength);
//
//    glEnd();
//}
