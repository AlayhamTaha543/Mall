#pragma once

#include "Texture.h"
class SkyBox {
public:
    Texture SKYFRONT, SKYBACK, SKYLEFT, SKYRIGHT, SKYUP, SKYDOWN;

    void loadSkyBox(const char* front, const char* back, const char* left, const char* right, const char* up, const char* down);
    void drawEnvironment(float x, float y, float z, float length, float width, float height);

};


