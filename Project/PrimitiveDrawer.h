#ifndef PRIMITIVEDRAWER_H
#define PRIMITIVEDRAWER_H
#include "Point.h"
#include "GL.H"
#include "GLU.H"
#include "Texture.h"
#include <vector>
#define DEF_D 5
class PrimitiveDrawer {
private:


public:
	PrimitiveDrawer();
	//GLdouble z1=0;
	void DrawPoint(Point point);
	void DrawLine(Point start, Point end);
	void DrawTriangle(Point v1, Point v2, Point v3);
	void DrawQuad(Point v1, Point v2, Point v3, Point v4);
	void DrawPolygon(Point v1, Point v2, Point v3, Point v4, Point v5);
	void drawquarteSphere(GLfloat radius, int slices, int stacks, float firstVertex[3]);
	void drawRectPrism(float l, float w, float h, float firstVertex[3]);
	void drawRectPrismw(float l, float w, float h, float firstVertex[3], Texture& wallTexture);
	void drawRectPrismwl(float l, float w, float h, float firstVertex[3], Texture& wallTexture, int lengthDivisions, int widthDivisions);
	void drawRectPrismU(float l, float w, float h, float firstVertex[3], Texture& wallTexture);
	void drawRectPrismz(float l, float w, float h, float firstVertex[3], Texture& wallTexture);
	void drawFence(float totalLength, float postSpacing, float postHeight);
	void drawMallWithDoor(float l, float w, float h, float firstVertex[3], Texture& wallTexture, Texture& doorTexture, float doorWidth, float doorHeight, float doorOpenAmount);
	void drawBuilding(float floorHeight, int numFloors, float width, float length, Texture& frontTexture, Texture& rightTexture, Texture& leftTexture);
	void drawRectPrismPold(float l, float w, float h, float firstVertex[3], float door1Start[2], float door1End[2], float door2Start[2], float door2End[2], Texture& wallTexture, Texture& groundTexture);
	void drawRoomWithOneDoor(float l, float w, float h, float firstVertex[3], Texture& wallTexture, Texture& groundTexture, Texture& topFaceTexture, Texture& glassTexture, Texture& outsideWallTexture);
	void drawResturant(float l, float w, float h, float firstVertex[3], Texture& wallTexture, Texture& groundTexture, Texture& topFaceTexture, Texture& glassTexture, Texture& outsideWallTexture);
	//void drawRectPrismPold(float l, float w, float h, float firstVertex[3], float door1Start[2], float door1End[2], float door2Start[2], float door2End[2], Texture& wallTexture);
	void drawRectPrismWithFront(float l, float w, float h, float firstVertex[3]);
	void drawTexturedPrism(float l, float w, float h, float firstVertex[3], Texture& texture);
	void drawRotatedDoor(float l, float w, float h, float firstVertex[3]);
	void drawFan(float height, float width, float length, float startIndex[3]);
	//void drawLand(float size, float yPosition, float color[3]);
	void drawCylinder(float radius, float height, int segments, float firstVertex[3]);
	void drawTexCylinder(float radius, float height, int segments, float firstVertex[3], Texture& texture);
	void drawOvalTableWithLegte(float topRadiusX, float topRadiusZ, float firstVertex[3], Texture& tabletopTexture);
	void drawOvalTableWithLeg(float topRadiusX, float topRadiusZ, float firstVertex[3]);
	void drawOvalPianot(float l, float w, float h, float firstVertex[3], Texture& wallTexture, Texture& groundTexture);
	void drawOvalPiano(float l, float w, float h, float firstVertex[3]);
	//void drawOvalTableWithLeg(float topRadiusX, float topRadiusZ, float topHeight, float legRadius, float legHeight, int legSegments, float firstVertex[3]);
	void drawTable(float topLength, float topWidth, float topHeight, float legWidth, float legHeight, float legOffsetX, float legOffsetY, float firstVertex[3]);
	void draw3DWall(float length, float height, float thickness, float firstVertex[3], Texture& wallTexture);
	void drawSplittedDoor(float doorWidth, float doorHeight, float thickness, float x, float y, float z, float openAngle, Texture& doorTexture);
	void drawUShape(float width, float length, float height, float firstVertex[3], Texture& topTexture, Texture& bottomTexture);
	void drawElectricStaircase(float stepWidth, float stepLength, float stepHeight, float numSteps, float firstVertex[3], float speed, Texture& stepTexture);
	void drawSquareWithPole(float squareSize, float poleHeight, Texture& squareTexture, Texture& poleTexture);
	void drawPool(float poolWidth, float poolLength, float poolDepth, float waterHeight, int waveCount, Texture& poolTexture, Texture& waterTexture);
	void drawRectAllTextureU(float l, float w, float h, float firstVertex[3], Texture& wallTexture, Texture& topTexture);
	void drawShelvesOnWalls(PrimitiveDrawer& primitiveDrawer, Texture& shelfTexture, Texture& boxTexture);
	void drawBoxesOnShelf(float shelfWidth, float shelfDepth, float shelfHeight, float boxSize, Texture& boxTexture);
	void drawEscalator(float stepWidth, float stepLength, float stepHeight, float escalatorLength, float escalatorHeight, int stepCount, Texture& stepTexture, Texture& handrailTexture);
	void drawUpwardEscalator(float stepWidth, float stepLength, float stepHeight, float escalatorLength, float escalatorHeight, int stepCount, Texture& stepTexture, Texture& handrailTexture);
	void drawLuxuryDisplayCabinet(float width, float height, float depth, Texture& frameTexture, float rotationAngle);
	void drawAccountingBox(float width, float height, float depth, Texture& outerTexture, Texture& innerTexture);
	void drawPainting(float width, float height, float depth, Texture& frameTexture, Texture& imageTexture, float imageScale);
	void drawRectangularMirror(float width, float height, float depth, Texture& frameTexture, Texture& glassTexture, Texture& imageTexture);
	void drawCylinder(float x, float y, float z, float radius, float height, int segments, Texture& texture);
	void drawClothesRack(float width, float height, float depth, Texture& woodTexture);
	void drawFancyShelves(float shelfWidth, float shelfDepth, float shelfHeight, int numShelves, float spacing, Texture& shelfTexture);
	void drawShelvesOnWalls(PrimitiveDrawer& primitiveDrawer, Texture& shelfTexture);
	void drawChandelier(float chandelierRadius, float chandelierHeight, Texture& chandelierTexture);
	void drawRectAllTexture(float l, float w, float h, float firstVertex[3], Texture& wallTexture);
	void drawOpenLaptop(float screenWidth, float screenHeight, float screenThickness, float keyboardWidth, float keyboardHeight, float keyboardThickness, float hingeWidth, float hingeHeight, float hingeThickness, float firstVertex[3], Texture& screenTexture, Texture& keyboardTexture, Texture& hingeTexture);
	void drawSofa(float position[3], Texture& texture1, Texture& texture2, Texture& texture3);
	void drawTableWithPs4(float baseVertex[3], Texture& ps41Texture, Texture& ps4Texture);
	void drawTV(float basePosition[3], Texture& frameTexture, Texture& screenTexture);
	void drawLaptop(float basePosition[3], float rotateAngle, Texture& baseTexture, Texture& screenTexture, Texture& keyboardTexture);
	void drawMovingEscalator(float stepWidth, float stepLength, int stepCount, float risePerStep, float movementSpeed, float firstVertex[3], Texture& stepTexture);
	//void drawMovingEscalator(float stepWidth, float stepLength, int stepCount, float risePerStep, float movementSpeed, float firstVertex[3], Texture& stepTexture, Texture& handrailTexture, Texture& sidePanelTexture);
	//void drawMovingEscalator(float stepWidth, float stepLength, float stepHeight, int stepCount, float movementSpeed, float firstVertex[3], Texture& stepTexture, Texture& handrailTexture, Texture& sidePanelTexture);
void drawTexturedquarteSphere(GLfloat radius, int slices, int stacks, float firstVertex[3], Texture& texture);
	void drawHalfSphere(GLfloat radius, int slices, int stacks, float firstVertex[3]);
	void drawRectPrismWalled2Front(float l, float w, float h, float firstVertex[3]);
	void drawRectPrismWalled2(float l, float w, float h, float firstVertex[3], Texture& wallTexture);
	void drawRectPrismWalled(float l, float w, float h, float firstVertex[3], Texture& wallTexture);
	void drawRectPrismWalledFront(float l, float w, float h, float firstVertex[3]);
	void drawFrontDoor(float l, float w, float h, float firstVertex[3], Texture& doorTexture, float rotationAngle);
	void drawDoorBetween(float l, float w, float h, float firstVertex[3], Texture& doorTexture, float rotationAngle);
	//void drawDoorBetween(float l, float w, float h, float firstVertex[3], Texture& doorTexture, float rotationAngle);
	void drawDoorBetween(float l, float w, float h, float firstVertex[3], Texture& doorTexture);
	//void drawDoorBetween(float l, float w, float h, float firstVertex[3]);
	void drawPackageR(float l, float w, float h, float firstVertex[3]);
	void drawPackage(float l, float w, float h, float firstVertex[3]);
	void drawParallelepiped(float x, float y, float z, float width, float height, float depth, Texture& texture);
	void drawBooksOnShelf(float x, float y, float z, float shelfWidth, float shelfHeight, float shelfDepth, int numBooks, Texture& bookTexture);
	void drawOpenShelfCabinet(float width, float height, float depth, float thickness, float position[3], int numShelves, Texture& wallTexture, Texture& shelfTexture, Texture bookTextures[]);
	void drawRoundRug3D(float center[3], float radius, float thickness, int segments, Texture& topTexture, Texture& sideTexture);
	void drawWallPanels(float position[3], float roomWidth, float roomHeight, float roomDepth, float thickness, float panelWidth, float panelHeight, Texture& panelTexture);
	void drawPiano(float pianoPosition[], float width, float height, float depth, Texture& bodyTexture, Texture& whiteKeyTexture, Texture& blackKeyTexture, Texture& barTexture, float rotationAngleY);
	void drawPianoChair(float chairPosition[], float width, float height, float depth, Texture& seatTexture, Texture& legTexture, float rotationAngleY);
	//void drawDoor(float l, float w, float h, float firstVertex[3]);
	//void Sphere();
};

#endif
