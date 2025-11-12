#include <iostream>
#include "glut.h"
#include "Camera.h"
#include <cmath>
#include "Point.h"
#include "PrimitiveDrawer.h"
#include "Texture.h"
#include <filesystem> // C++17 and later
#include "SkyBox.h"
#include "Model_3DS.h"
#include "AudioManager.h"

//a struct to manage colors
struct color3f
{
	float r, g, b;
	color3f() { r = 0; g = 0; b = 0; }
	color3f(float r, float g, float b) { this->r = r; this->g = g; this->b = b; }
};
AudioManager audioManager;
//an struct to manage 3d points
float lightRadius = 5.0f; // Radius of the circular path
float lightSpeed = 0.001f; // Speed of the light movement
float lightHeight = 2.0f; // Height of the light above the scene
Model_3DS myModel,VW, bigTree,smallTree,grass,vase,airCraft,tableRes;
GLfloat water;
Texture doorTexture,water2, wallTexture, sink, fan,build2,sidewalk,frontmall,road,oldWood,stairs,mirrorTexture,p1,p2,p3,p4,p5,p6,p7,p8,p9, picLogo,ground1,ground2,ground3,floor1;//////////////////////////////////////////textures
GLdouble a = 0,garden=0;
SkyBox skyBox;
int g_iWidth = 800;
int g_iHeight = 600;
const float g_fNear = 0.01;
const float g_fFar = 100.f;
color3f g_background;
//camera variables
Camera g_camera;
bool g_key[256];	//all keys 2^8
bool g_shift_down = false;
bool g_fps_mode = false;
bool g_mouse_left_down = false;
bool g_mouse_right_down = false;
// Movement settings
const float g_translation_speed = 0.8;
const float g_rotation_speed = M_PI / 180 * 0.05;

//definition of all functions of glut and camera (and the display)
//all these functions are defined below the main function
void display();
void reshape(int w, int h);
void init();
void keyboard(unsigned char key, int x, int y);
void keyboardup(unsigned char key, int x, int y);
void mousemotion(int x, int y);
void mouse(int button, int state, int x, int y);
void timer(int value);
void idle();
void menucreate();
void menufunction(int option);
Texture bookTexture0,food, bookTexture1, bookTexture2, bookTexture3, bookTexture4, bookTexture5, topTexture, sideTexture, panelTexture1, panelTexture2, pianoTexture, pianoKeyTexture;
Texture roomWall,logo1,logo2,logo3,logo4, roomWall4, groundTexture, bath, tablet,park,resturantLogo,restRoof, baseTexture, furLogo;///////////////////////////////////texture
Texture pes1, sofa, black, ps4, keyBord, lapScreen1, lapScreen2, realMadrid,wallout,door22;
int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(g_iWidth, g_iHeight);
	glutCreateWindow("Program");
	init();
	glutDisplayFunc(display);
	glutIdleFunc(idle);
	glutReshapeFunc(reshape);
	glutKeyboardFunc(keyboard);
	glutMouseFunc(mouse);
	glutMotionFunc(mousemotion);
	glutPassiveMotionFunc(mousemotion);
	glutKeyboardUpFunc(keyboardup);
	/*if (!audioManager.loadWavFile("C:\\Users\\alayham\\Downloads\\sss.wav")) {
		std::cerr << "Failed to load audio file" << std::endl;
		return -1;
	}*/
	glutTimerFunc(1, timer, 0);
	glutMainLoop();
}

//is invoke by init function and created the menus options
void menucreate()
{
	int backgroundmenu = glutCreateMenu(menufunction);
	glutAddMenuEntry("Red", 0);
	glutAddMenuEntry("Blue", 1);
	glutAddMenuEntry("Green", 2);
	glutAddMenuEntry("Yellow", 3);
	glutAddMenuEntry("Default", 4);

	int mainmenu = glutCreateMenu(menufunction);
	glutAddSubMenu("Color", backgroundmenu);

	glutAddMenuEntry("Light On", 5);
	glutAddMenuEntry("Light Off", 6);
	glutAddMenuEntry("Exit", 7);

	glutAttachMenu(GLUT_RIGHT_BUTTON);
}

//used when click on menu
void menufunction(int option)
{
	if (option == 0)	//red color
	{
		g_background.r = 1;
		g_background.g = 0;
		g_background.b = 0;
	}
	else if (option == 1)	//blue color
	{
		g_background.r = 0;
		g_background.g = 0;
		g_background.b = 1;
	}
	else if (option == 2)	//green color
	{
		g_background.r = 0;
		g_background.g = 1;
		g_background.b = 0;
	}
	else if (option == 3)	//orange color
	{
		g_background.r = 255;
		g_background.g = 153;
		g_background.b = 0;
	}
	else if (option == 4)	//default color (black)
	{
		g_background.r = 0;
		g_background.g = 0;
		g_background.b = 0;
	}
	else if (option == 5)	//light on
	{
		glEnable(GL_LIGHTING);
		glEnable(GL_LIGHT0);
		glEnable(GL_LIGHT1);
		glEnable(GL_COLOR_MATERIAL);
	}
	else if (option == 6)	//light off
	{
		glDisable(GL_LIGHTING);
	}
	else if (option == 7)	//exit of application
		exit(0);
	glutPostRedisplay();
}
bool active = true;
GLdouble a1 = 0, a2 = 0;
static void key() {
	if (active) {
		a1 += 0.1;
	}
}
// Global variables for light position
float posX = 0.0f, posY = 0.0f, posZ = 0.0f;
//the entry point to display objects
void display()
{
	key();
	//bool active = true;
	float time = glutGet(GLUT_ELAPSED_TIME) * lightSpeed;
	float posX = lightRadius * cos(time);
	float posZ = lightRadius * sin(time);
	float posY = lightHeight;
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glClearColor(g_background.r, g_background.g, g_background.b, 1.0);
	glLoadIdentity();
	g_camera.Refresh();	//to update the camera position
	// Update light position
	float Lightpos[] = { posX, posY, posZ, 1.0f };
	glLightfv(GL_LIGHT1, GL_POSITION, Lightpos);
	Point point = Point(0, 2, 0);
	PrimitiveDrawer primitiveDrawer = PrimitiveDrawer();
	/*if (active) {
		primitiveDrawer.z1 += 0.01;
	}*/
	glTranslated(0, 0, -15);
	float di = -std::sqrt(std::pow(1 / 2, 2) + std::pow(1 / 2, 2) + std::pow(1 / 2, 2));
	gluLookAt(0.0, 0.0, 5.0, // Eye position
		0.0, 0.0, 0.0, // Look-at point
		0.0, 1.0, 0.0); // Up vector
	float door1Start[2] = { -2.0f, -3.0f }; // Door 1 start x and y
	float door1End[2] = { 0.5f, -3.0f };    // Door 1 end x and y
	float door2Start[2] = { 12.0f, -3.0f };  // Door 2 start x and y
	float door2End[2] = { 16.5f, -3.0f };    // Door 2 end x and y
	float roomVertex[] = { -8.0f, -3.0f, 0.0f };
	float doorVertex[] = { -8.0f, -3.0f, 1.0f };
	float landVertex[] = { -100.0f, -3.2f, 200.0f };
	float rightDoorStart[] = { 0.0f, -7.0f };
	float rightDoorEnd[] = { 0.0f, -5.0f };
	glPushMatrix();////////////////////////////////////mall
	skyBox.drawEnvironment(40, 0, 20, 200, 200, 200);
	primitiveDrawer.drawRectPrism(300, 300, 0.1, landVertex);
	primitiveDrawer.drawMallWithDoor(90, 1, 26, doorVertex, wallout, door22, 10, 6, a2);
	primitiveDrawer.drawRectPrismPold(90, 60, 26, roomVertex, door1Start, door1End, door2Start, door2End, roomWall, groundTexture);//width,depth,height
	///////////////////////////////////////////////////inside mall
	glPushMatrix();////////////////////////////////////////first store
	float roomVertex1[] = { -8.0f, -3.0f, 0.0f };
	glRotated(90, 0, 1, 0);
	glTranslated(8.1, 0.1, 12.08);
	primitiveDrawer.drawSplittedDoor(5.99, 7.5, 0.1, -1, -3, 0, a, tablet);

	primitiveDrawer.drawRoomWithOneDoor(20, 19.6, 10, roomVertex1, roomWall4, groundTexture, restRoof, logo1, ground1);//width,depth,height
	glPushMatrix();
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//=====================================================================================================================================
	//=====================================================================================================================================
	//=====================================================================================================================================

	float leftStand[] = { -7.9f, -3.0f, -0.2f }; //////////////////left
	primitiveDrawer.drawRectAllTexture(3, 15.8, 2, leftStand, black);

	float centerStand[] = { -7.9f, -3.0f, -16.0f }; //////////////////center
	primitiveDrawer.drawRectAllTexture(19.85, 4, 2, centerStand, black);

	float rightStand[] = { 8.9f, -3.0f, -0.2f }; //////////////////right
	primitiveDrawer.drawRectAllTexture(3.05, 15.8, 2, rightStand, black);

	float inCenterStand[] = { 0.0f, -3.0f, -5.0f }; //////////////////inCenter
	primitiveDrawer.drawRectAllTexture(3.05, 8.0, 2, inCenterStand, black);


	//=====================================================================================================================================



	float upleftStand[] = { -7.9f, 2.5f, -0.2f }; //////////////////upleft
	primitiveDrawer.drawRectAllTexture(3, 15.8, 0.5, upleftStand, black);

	float upcenterStand[] = { -7.9f, 2.5f, -16.0f }; //////////////////upcenter
	primitiveDrawer.drawRectAllTexture(19.85, 4, 0.5, upcenterStand, black);

	float uprightStand[] = { 8.9f, 2.5f, -0.2f }; //////////////////upright
	primitiveDrawer.drawRectAllTexture(3.05, 15.8, 0.5, uprightStand, black);



	float lap1[] = { -6.9,-1,-4.5 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap1, -90, ps4, lapScreen1, keyBord);

	float lap2[] = { -6.9,-1,-9 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap2, -90, black, lapScreen2, keyBord);

	float lap3[] = { -6.9,-1,-13.5 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap3, -90, wallTexture, lapScreen1, keyBord);

	float lap4[] = { -6.0,-1,-18 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap4, -120, ps4, lapScreen2, keyBord);

	float lap5[] = { -0.70,-1,-18.7 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap5, -180, black, lapScreen1, keyBord);

	float lap6[] = { 3.4,-1,-18.7 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap6, -180, wallTexture, lapScreen2, keyBord);


	float lap7[] = { 7.6,-1,-18.7 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap7, -180, ps4, lapScreen1, keyBord);

	float lap8[] = { 11.5,-1,-17 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap8, -220, black, lapScreen2, keyBord);

	float lap9[] = { 11.2,-1,-12 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap9, -270, wallTexture, lapScreen1, keyBord);

	float lap10[] = { 11.2,-1,-8 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap10, -270, ps4, lapScreen2, keyBord);

	float lap11[] = { 11.2,-1,-4 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lap11, -270, black, lapScreen1, keyBord);



	float lapup1[] = { -6.9,3,-4.5 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup1, -90, wallTexture, lapScreen1, keyBord);

	float lapup2[] = { -6.9,3,-9 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup2, -90, ps4, lapScreen1, keyBord);

	float lapup3[] = { -6.9,3,-13.5 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup3, -90, black, lapScreen2, keyBord);

	float lapup4[] = { -6.0,3,-18 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup4, -120, wallTexture, lapScreen2, keyBord);

	float lapup5[] = { -0.70,3,-18.7 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup5, -180, ps4, lapScreen1, keyBord);

	float lapup6[] = { 3.4,3,-18.7 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup6, -180, black, lapScreen1, keyBord);


	float lapup7[] = { 7.6,3,-18.7 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup7, -180, wallTexture, lapScreen2, keyBord);

	float lapup8[] = { 11.5,3,-17 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup8, -220, ps4, lapScreen2, keyBord);

	float lapup9[] = { 11.2,3,-12 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup9, -270, black, lapScreen1, keyBord);

	float lapup10[] = { 11.2,3,-8 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup10, -270, wallTexture, lapScreen2, keyBord);

	float lapup11[] = { 11.2,3,-4 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapup11, -270, ps4, lapScreen1, keyBord);



	float lapcen1[] = { 1,-1,-11.5 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapcen1, -90, black, lapScreen2, keyBord);

	float lapcen2[] = { 2.2,-1,-5.5 }; //////////////////upleft
	primitiveDrawer.drawLaptop(lapcen2, -270, wallTexture, lapScreen1, keyBord);


	//=============================================================================== ======================================================
	//=====================================================================================================================================
	//=====================================================================================================================================
	glPopMatrix();

	glPopMatrix();////////////////////////////////////////end first store
	
	
	glPushMatrix();////////////////////////////////////////2 store
	float roomVertex2[] = { 0.0f, -3.0f, 0.0f };
	glRotated(90, 0, 1, 0);
	glTranslated(24.1, 0.1, 12.08);

	primitiveDrawer.drawSplittedDoor(5.99, 7.5, 0.1, 7, -3, 0, a, tablet);
	primitiveDrawer.drawRoomWithOneDoor(20, 19.6, 10, roomVertex2, roomWall4, groundTexture, restRoof, logo2, ground1);//width,depth,height
	
	//===================================================================================================================================== 
 //======================================================== LEFT FIRST TABLE ========================================================== 
 //===================================================================================================================================== 
	float inCenterStand1[] = { 5.0f, -3.0f, -3.5f };
	primitiveDrawer.drawSofa(inCenterStand1, sofa, sofa, sofa);

	float inCenterStand11[] = { 1.2f, -2.0f, -5.0f };
	primitiveDrawer.drawTableWithPs4(inCenterStand11, ps4, black);

	float inCenterStand12[] = { 0.01f, -0.5, -3.0f };
	primitiveDrawer.drawTV(inCenterStand12, black, pes1);




	//===================================================================================================================================== 
	//======================================================== LEFT SECOND TABLE ========================================================== 
	//=====================================================================================================================================


	glPushMatrix();
	float inCenterStand2[] = { 0, 0, -0.5 };
	glTranslated(5.0f, -3.0f, -11.5f);
	primitiveDrawer.drawSofa(inCenterStand2, sofa, sofa, sofa);
	float inCenterStand21[] = { -3.8, 1, -2.1 };
	primitiveDrawer.drawTableWithPs4(inCenterStand21, ps4, ps4);
	float inCenterStand22[] = { -4.99, 2.45, -0.2 };
	primitiveDrawer.drawTV(inCenterStand22, black, pes1);

	glPopMatrix();

	//===================================================================================================================================== 
	//======================================================== RIGHT FIRST TABLE ========================================================== 
	//=====================================================================================================================================

	glPushMatrix();
	float inCenterStand3[] = { 0, 0, -0.5 };
	glTranslated(15, -3.0, -9.9);

	glRotated(180, 0, 1, 0);
	primitiveDrawer.drawSofa(inCenterStand3, sofa, sofa, sofa);
	float inCenterStand31[] = { -3.8, 1, -2.1 };
	primitiveDrawer.drawTableWithPs4(inCenterStand31, black, black);
	float inCenterStand32[] = { -4.99, 2.45, -0.2 };
	primitiveDrawer.drawTV(inCenterStand32, black, pes1);

	glPopMatrix();
	//===================================================================================================================================== 
	//======================================================== RIGHT SECOND TABLE ========================================================== 
	//=====================================================================================================================================
	glPushMatrix();
	float inCenterStand4[] = { 0, 0, -0.5 };
	glTranslated(15, -3.0, -18.9);
	glRotated(180, 0, 1, 0);
	primitiveDrawer.drawSofa(inCenterStand4, sofa, sofa, sofa);

	float inCenterStand41[] = { -3.8, 1, -2.1 };
	primitiveDrawer.drawTableWithPs4(inCenterStand41, black, black);
	float inCenterStand42[] = { -4.99, 2.45, -0.2 };
	primitiveDrawer.drawTV(inCenterStand42, black, pes1);
	glPopMatrix();
	//===================================================================================================================================== 
	//============================================================= Light  TABLE ========================================================== 
	//=====================================================================================================================================

	float inCenterStand51[] = { 4.5, 2.5, -19.78 };
	primitiveDrawer.drawRectAllTexture(2, 0.2, 3, inCenterStand51, realMadrid);

	float inCenterStand52[] = { 13.5, 2.5, -19.78 };
	primitiveDrawer.drawRectAllTexture(2, 0.2, 3, inCenterStand52, realMadrid);


	//=====================================================================================================================================
	//=====================================================================================================================================

	glPopMatrix();////////////////////////////////////////end 2 store
	glPushMatrix();////////////////////////////////////////3 store  right right
	float roomVertex3[] = { -8.0f, -3.0f, 0.0f };
	glRotated(270, 0, 1, 0);
	glTranslated(-12.1, 0.1, -61.88);

	primitiveDrawer.drawSplittedDoor(5.99, 7.5, 0.1, -1, -3, 0, a, tablet);
	primitiveDrawer.drawRoomWithOneDoor(20, 19.5, 10, roomVertex3, roomWall4, groundTexture, restRoof, logo3, ground1);//width,depth,height
	float roomPosition3[3] = { -8.0f, -3.0f, 0.0f }; // Room Location
	float roomWidth = 20.0f;
	float roomHeight = 10.0f;
	float roomDepth = 20.0f;
	glPushMatrix();
	Texture bookTextures[6] = { bookTexture0,bookTexture1, bookTexture2, bookTexture3, bookTexture4 ,bookTexture5 };
	// Caabinate Measurement :
	float cabinateWidth = 17.0f;
	float cabinateHeight = 9.0f;
	float cabinateDepth = 2.0f;
	float cabinateThickness = 0.2f;
	float cabinetPosition[] = { -7.0f, -2.97f, -17.70f }; // Cabinate Location
	// Drawing Cabinate with Non-Front Side :
	primitiveDrawer.drawOpenShelfCabinet(cabinateWidth, cabinateHeight, cabinateDepth, cabinateThickness, cabinetPosition, 5, wallTexture, groundTexture, bookTextures);
	glPopMatrix();


	//----------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------- Rug : -----------------------------------------------------------------


	glPushMatrix();
	// Rug Measurement : 
	float center[] = { 2.0f,-2.97f,-10.0f }; // Rug Loaction
	float rugRadius = 5.0f; // Rug Radius
	float rugThickness = 0.1f; // Rug Thickness
	int rugSegments = 64; // Number of Segments to represent The Rug circly
	// Drawing a Rug :
	primitiveDrawer.drawRoundRug3D(center, rugRadius, rugThickness, rugSegments, topTexture, sideTexture);
	glPopMatrix();


	//----------------------------------------------------------------------------------------------------------------------------------


	glPopMatrix();////////////////////////////////////////end 3 store
	glPushMatrix();////////////////////////////////////////4 store  right left
	float roomVertex4[] = { 0.0f, -3.0f, 0.0f };
	glRotated(270, 0, 1, 0);
	glTranslated(-45.1, 0.1, -61.88);
	glPushMatrix();
	glTranslated(0, 0, 0.18);
	primitiveDrawer.drawSplittedDoor(5.95, 7.5, 0.18, 7.08, -3, -0.1, a, tablet);
	glPopMatrix();

	primitiveDrawer.drawRoomWithOneDoor(20, 19.5, 10, roomVertex4 , roomWall4, groundTexture, restRoof, logo4, ground1);//width,depth,height
	// Measures of Wall Panel :
	float panelWidth2 = 2.4f;
	float panelHeight2 = 2.5f;
	float panelThickness2 = 0.2f;
	float roomPosition4[] = { 0.1f, -3.0f, 0.0f };
	float roomWidth2 = 19.8f;
	float roomHeight2 = 10.0f;
	float roomDepth2 = 19.0f;

	// Drawing Panels around the Room :
	primitiveDrawer.drawWallPanels(roomPosition4, roomWidth2, roomHeight2, roomDepth2, panelThickness2, panelWidth2, panelHeight2, panelTexture2);

	// رسم البيانو داخل الغرفة
	glPushMatrix();
	// Measurements of Piano :
	float pianoPosition[] = { roomPosition4[0] + 38.0f ,roomPosition4[1] + 2.92f,roomPosition4[2] + 34.5f };
	float pianoWidth = 5.0f;
	float pianoHeight = 5.5f;
	float pianoDepth = 1.5f;
	glRotated(10, 0, 1, 0);
	glTranslated(-35.0, -3.0, -50.0); // تحديد موقع البيانو داخل الغرفة (قرب الجدار الخلفي مثلاً)
	primitiveDrawer.drawPiano(pianoPosition, pianoWidth, pianoHeight, pianoDepth, pianoTexture, roomWall, roomWall4, pianoKeyTexture, 45.0f); // استدعاء دالة رسم البيانو مع الأبعاد والنقش
	glPopMatrix();
	// رسم كرسي البيانو
	glPushMatrix();
	float chairPosition[] = { pianoPosition[0] - 34.0f, pianoPosition[1] - 3.0f, pianoPosition[2] - 49.0f }; // تحديد موقع الكرسي أمام البيانو
	float chairWidth = 2.0f;
	float chairHeight = 1.5f;
	float chairDepth = 1.0f;
	primitiveDrawer.drawPianoChair(chairPosition, chairWidth, chairHeight, chairDepth, pianoKeyTexture, roomWall4, 55.0f); // استدعاء دالة رسم الكرسي
	glPopMatrix();

	glPopMatrix();////////////////////////////////////////end 4 store
	
	
	
	glPushMatrix();//////////////////////////////////////////roof
	float firstVertex[3] = { 20.0f, 0.0f, 0.0f };  
	glTranslated(37, 7.8, 30);
	glRotated(90, 0, 1, 0);
	// Call the method to draw the "U" shape with the given dimensions and textures
	primitiveDrawer.drawUShape(20.0f, 12.0f, 5.0f, firstVertex, groundTexture, groundTexture);
;
	float wallUVertexL[3] = { -0.1f, 0.0f, 0.0f };///////////the x axis is on the z axis
	glRotated(90, 0, 1, 0);
	glTranslated(10, 0, 65);
	primitiveDrawer.drawRectPrismU(0.4, 25.4, 5, wallUVertexL, wallTexture);
	
	glTranslated(-20, 0, 0);
	float wallUVertexR[3] = { -0.2f, 0.0f, 0.0f };///////////the x axis is on the z axis
	primitiveDrawer.drawRectPrismU(0.4, 25.5, 5, wallUVertexR, wallTexture);
	glPopMatrix();////////////////////////////////////roof
	
	
	glPushMatrix();////////////////////////////////////////floor 2 ground LEFT
	float floorVertex1[] = { -7.9f, 7.12f, 0.0f };
	primitiveDrawer.drawRectPrismwl(35, 59.9,0.7, floorVertex1, stairs,10,10);
	glPopMatrix();///////////////////////////////////////////end floor 2 ground LEFT
	
	glPushMatrix();////////////////////////////////////////floor 2 ground RIGHT
	float floorVertex2[] = { 47.1f, 7.12f, 0.0f };
	primitiveDrawer.drawRectPrismwl(34.8, 59.9, 0.9, floorVertex2,stairs,10,10);
	glPopMatrix();///////////////////////////////////////////end floor 2 ground RIGHT
	glPushMatrix();////////////////////////////////////////floor 2 ground CENTER
	float floorVertex3[] = { 26.0f, 7.11f, -35.0f };
	primitiveDrawer.drawRectPrismwl(35, 24.9, 0.9, floorVertex3, stairs,10,10);
	glPopMatrix();///////////////////////////////////////////end floor 2 ground CENTER


	glPushMatrix();////////////////////////////////////////////////ESCALATOR
	glTranslated(36, -2.6, -23.5);
	float stepWidth = 4.0f;  // Width of a single step
	float stepLength = 2.0f; // Length of a single step
	float stepHeight = 0.5f; // Height of each step
	float numSteps = 20;     // Number of steps on the escalator
	float speed = 1.8f;      // Speed at which steps move upwards

	primitiveDrawer.drawEscalator(stepWidth, stepLength, stepHeight,10.0f,10.0f, numSteps, groundTexture, groundTexture);
	float escVertex1[] = { 0.0f, -2.11f, 0.0f };///////////////////////////back of up escalator 
	glPushMatrix();
	glRotated(45, 1, 0, 0);
	primitiveDrawer.drawRectPrismw(4, 14.5, 0.9, escVertex1, stairs);
	glPushMatrix();////////////////////////////////////////////////////////back of down escalator
	glTranslated(-5.1, 0, 0);
	primitiveDrawer.drawRectPrismw(4, 14.5, 0.9, escVertex1, stairs);
	glPopMatrix();/////////////////////////////////////////////////////////////////////////////back of down escalator
	glPopMatrix();///////////////////////////////////////////////////////////////////////////////back of up escalator
	
	float escVertexr[] = { -0.01f, -1.8f, -0.9f };///////////////////////////
	
	glPushMatrix();//////////////////////////////////////////////////////////////////////////////right left
	glRotated(45, 1, 0, 0);
	primitiveDrawer.drawRectPrismw(0.2, 13.5, 4, escVertexr, stairs);
	
	glPushMatrix();/////////////////////////////////////////////////////////////////////right right
	glTranslated(4.1, 0, 0);
	primitiveDrawer.drawRectPrismw(0.2, 13.5, 4, escVertexr, stairs);
	glPopMatrix();///////////////////////////////////////\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\right right
	
	glPushMatrix();/////////////////////////////////////////////////////////right left escalator
	glTranslated(-1.1, 0, 0);
	primitiveDrawer.drawRectPrismw(0.2, 13.5, 4, escVertexr, stairs);
	glPopMatrix();///////////////////////////////////////////////////////////////right left escalator
	glPushMatrix();///////////////////////////////////////////////////////left left escalator
	glTranslated(-5, 0, 0);
	primitiveDrawer.drawRectPrismw(0.2, 13.5, 4, escVertexr, stairs);
	glPopMatrix();/////////////////////////////////////////////////////////left left escalator


	glPopMatrix();///////////////////////////////////////////////////////////////////////////////right left
	float escVertexgro[] = { -0.05f, -0.4f, 1.0f };///////////////////////////
	primitiveDrawer.drawRectPrismw(0.223, 2.5, 3.5, escVertexgro, stairs);
	glPushMatrix();
	glTranslated(4, 0, 0);
	primitiveDrawer.drawRectPrismw(0.223, 2.5, 3.7, escVertexgro, stairs);
	glPopMatrix();
	glPushMatrix();
	glTranslated(-1, 0, 0);
	primitiveDrawer.drawRectPrismw(0.223, 2.5, 3.7, escVertexgro, stairs);
	glPopMatrix();
	glPushMatrix();
	glTranslated(-5, 0, 0);
	primitiveDrawer.drawRectPrismw(0.223, 2.5, 3.7, escVertexgro, stairs);
	glPopMatrix();
	glTranslated(-5, 0, 0);
	primitiveDrawer.drawUpwardEscalator(stepWidth, stepLength, stepHeight, 10.0f, 10.0f, numSteps, groundTexture, ground1);
	glPopMatrix();

	glPushMatrix();////////////////////////////////////////first upper store RESTURANT
	float roomVertex11[] = { -8.0f, -3.0f, 0.0f };
	glRotated(90, 0, 1, 0);
	glTranslated(8.1, 11.1, 12.08);
	primitiveDrawer.drawSplittedDoor(14.99, 7.4, 0.1, 9.5, -3, 0, a, tablet);
	glPushMatrix();///////////////////////////////////////////////////////////first table left left 
	glTranslated(-3, -3, -3);
	tableRes.Draw(0.9);
	float table1[] = { 3.0f, 2.0f, -1.0f };
	primitiveDrawer.drawOvalTableWithLegte(3,2, table1, tablet);
	float cylinder1[] = { 3.0f, 0.0f, -1.5f };
	primitiveDrawer.drawTexCylinder(0.3, 2, 10, cylinder1, roomWall);
	float table2[] = { 3.0f, 2.0f, -11.0f };
	primitiveDrawer.drawOvalTableWithLegte(3, 2, table2, tablet);
	float cylinder2[] = { 3.0f, 0.0f, -11.0f };
	primitiveDrawer.drawTexCylinder(0.3, 2, 10, cylinder2, roomWall);
	float table3[] = { 15.0f, 2.0f, -11.0f };
	primitiveDrawer.drawOvalTableWithLegte(2, 2, table3, tablet);
	float cylinder3[] = { 15.0f, 0.0f, -11.0f };
	primitiveDrawer.drawTexCylinder(0.3, 2, 10, cylinder3, roomWall);
	float table4[] = { 23.0f, 2.0f, -11.0f };
	primitiveDrawer.drawOvalTableWithLegte(2, 2, table4, tablet);
	float cylinder4[] = { 23.0f, 0.0f, -11.0f };
	primitiveDrawer.drawTexCylinder(0.3, 2, 10, cylinder4, roomWall);
	glPushMatrix();
	glTranslated(0, 0, -3);
	tableRes.Draw(0.9);
	glPopMatrix();
	glPushMatrix();
	glTranslated(0, 0, -9);
	tableRes.Draw(0.9);
	float inCenterStandz[] = { 35.0f, 0.0f, 11.9f }; //////////////////inCenter
	glPushMatrix();
	primitiveDrawer.drawRectAllTextureU(3.05, 19.9, 4, inCenterStandz, black,food);
	glPopMatrix();
	glPopMatrix();////////////////////////////////////////////
	glPushMatrix();/////////////////////////////////////////////inner left
	glTranslated(0, 0, -13);
	tableRes.Draw(0.9);
	glPopMatrix();/////////////////////////////////////////////inner left
	
	
	glPushMatrix();

	glTranslated(6, 0, 0);
	glRotated(180, 0, 1, 0);///////////////////////////////rotated chairs
	tableRes.Draw(0.9);
	glPushMatrix();
	glTranslated(0, 0, 12);
	tableRes.Draw(0.9);
	glPopMatrix();

	glTranslated(0, 0, 3);

	tableRes.Draw(0.9);
	glTranslated(0, 0, 6);

	tableRes.Draw(0.9);

	glTranslated(-12, 0, 2);

	tableRes.Draw(0.9);
	glPushMatrix();
	glTranslated(6, 0, 0);
	glRotated(180, 0, 1, 0);
	tableRes.Draw(0.9);
	glTranslated(8.5, 0, 0);
	tableRes.Draw(0.9);

	glPopMatrix();
	glTranslated(-8, 0, 0);

	tableRes.Draw(0.9);

	glPopMatrix();
	//primitiveDrawer
	glPopMatrix();///////////////////////////////////////////////////////////////////////
	primitiveDrawer.drawResturant(50, 19.6, 14.8, roomVertex11, roomWall4, groundTexture,restRoof,resturantLogo, ground1);//width,depth,height
	glPopMatrix();////////////////////////////////////////end upper first store
	
	
	glPushMatrix();////////////////////////////////////////3 upper store right right
	float roomVertex33[] = { -8.0f, -3.0f, 0.0f };
	glRotated(270, 0, 1, 0);
	glTranslated(-12.1, 11.1, -61.88);
	
	primitiveDrawer.drawSplittedDoor(5.99, 7.5, 0.1, -1, -3, 0, a, tablet);

	primitiveDrawer.drawRoomWithOneDoor(20, 19.6, 10, roomVertex33, roomWall4, groundTexture, restRoof, picLogo, ground1);//width,depth,height
	
	glPushMatrix();
	glTranslated(-13.1, 2, -6);
	primitiveDrawer.drawShelvesOnWalls(primitiveDrawer, baseTexture, baseTexture);
	glPopMatrix();

	// رسم خزانة العرض الفاخرة
	glPushMatrix();
	glTranslated(-10.800, -3, -3);
	primitiveDrawer.drawLuxuryDisplayCabinet(3.0f, 5.0f, 2.0f, baseTexture, 45.0f);
	glPopMatrix();
	// علاقة 
	glPushMatrix(); // حفظ المصفوفة الحالية
	{
		glTranslated(-28.1, -0.3, -19);
		
		primitiveDrawer.drawClothesRack(7.0f, 5.5f, 2.5f, baseTexture); ;
	}
	glPopMatrix();
	glPushMatrix(); // حفظ المصفوفة الحالية
	{
		glTranslated(-15.1, -3, -17);
		glRotated(320, 0, 1, 0);
		primitiveDrawer.drawRectangularMirror(4.0f, 6.0f, 0.1f, baseTexture, baseTexture, mirrorTexture);
	}
	glPopMatrix();
	// رسم الثريا
	glPushMatrix(); // حفظ المصفوفة الحالية (لرسم الثريا)
	{
		// تحديد موقع الثريا داخل الغرفة
		glRotated(270, 0, 1, 0); // تدوير الثريا
		glTranslated(-13.1, 6, 22); // نقل الثريا إلى الموقع المطلوب

		// رسم الثريا الفاخرة مع الخيط والمصباح
		float chandelierRadius = 2.0f;  // نصف قطر الثريا
		float chandelierHeight = 0.5f;  // ارتفاع الثريا
		primitiveDrawer.drawChandelier(chandelierRadius, chandelierHeight, baseTexture); // رسم الثريا
	}
	glPopMatrix(); // استعادة المصفوفة السابقة (لرسم الثريا)
	glPopMatrix();////////////////////////////////////////end upper  3 store


	glPushMatrix();////////////////////////////////////////4 upper store right left 
	float roomVertex5[] = { 0.0f, -3.0f, 0.0f };
	glRotated(270, 0, 1, 0);
	glTranslated(-45.1, 11.1, -61.88);
	glPushMatrix();
	glTranslated(0, 0, 0.18);
	primitiveDrawer.drawSplittedDoor(5.95, 7.5, 0.18, 7.08, -3, -0.1, a, tablet);
	glPopMatrix(); 
	primitiveDrawer.drawRoomWithOneDoor(20, 19.6, 10, roomVertex5, roomWall4, groundTexture, restRoof, furLogo, ground1);//width,depth,height
	glPushMatrix();
	glTranslated(30, -3, -5);
	glRotated(90, 0, 1, 0);
	primitiveDrawer.drawAccountingBox(3.0f, 2.0f, 1.5f, baseTexture, baseTexture);
	glPopMatrix();

	glPushMatrix();
	glTranslated(30, -3, -5);
	glRotated(80, 0, 1, 0);
	primitiveDrawer.drawAccountingBox(3.0f, 1.8f, 1.5f, baseTexture, baseTexture);
	glPopMatrix();


	glPushMatrix();
	glTranslated(27, 3, -19.5);
	primitiveDrawer.drawPainting(2.0f, 3.0f, 0.1f, baseTexture, p1, 0.8f);
	glPopMatrix();

	glPushMatrix();
	glTranslated(30, 1, -19.5);
	primitiveDrawer.drawPainting(2.0f, 3.0f, 0.1f, baseTexture, p2, 0.8f);
	glPopMatrix();


	glPushMatrix();
	glTranslated(35, -1, -19.5);
	primitiveDrawer.drawPainting(3.0f, 5.0f, 0.1f, baseTexture, p3, 0.8f);
	glPopMatrix();

	glPushMatrix();
	glTranslated(39, 1, -19.5);
	primitiveDrawer.drawPainting(2.0f, 3.0f, 0.1f, baseTexture, p4, 0.8f);
	glPopMatrix();

	glPushMatrix();
	glTranslated(42, 3, -19.5);
	primitiveDrawer.drawPainting(2.0f, 3.0f, 0.1f, baseTexture, p6, 0.8f);
	glPopMatrix();

	glPushMatrix();
	glTranslated(44.7, 3, -15.5);
	glRotated(270, 0, 1, 0);
	primitiveDrawer.drawPainting(2.0f, 3.0f, 0.1f, baseTexture, p5, 0.8f);
	glPopMatrix();


	glPushMatrix();
	glTranslated(44.7, -1, -10);
	glRotated(270, 0, 1, 0);
	primitiveDrawer.drawPainting(3.0f, 5.0f, 0.1f, baseTexture, p7, 0.8f);
	glPopMatrix();

	glPushMatrix();
	glTranslated(44.7, 3, -5);
	glRotated(270, 0, 1, 0);
	primitiveDrawer.drawPainting(2.0f, 3.0f, 0.1f, baseTexture, p8, 0.8f);
	glPopMatrix();

	glPushMatrix();
	glTranslated(25.9, -1, -12);
	glRotated(90, 0, 1, 0);
	primitiveDrawer.drawPainting(3.0f, 5.0f, 0.1f, baseTexture, p9, 0.8f);
	glPopMatrix();

	glPopMatrix();////////////////////////////////////////end upper 4 store
	
	
	
	glPopMatrix();/////////////////////////////////////////////////////////////mall
	
	////////////////////////////////////////////////////////////////////OUTSIDE
	glPushMatrix();///////////////////////////////////////////////////////////BUILDINGS
	glTranslated(-27, -2, 90);
	glRotated(180, 0, 1, 0);

	glPushMatrix();///////////////////////////////////////////////////corner
	glRotated(-30, 0, 1, 0);
	primitiveDrawer.drawBuilding(5, 8, 20, 40, doorTexture, build2, build2);

	glPopMatrix();/////////////////////////////////////////////////////////corner
	glPushMatrix();//////////////////////////////////////////////B 1
	glTranslated(-30, 0, 0);
	primitiveDrawer.drawBuilding(5, 5, 20, 25, doorTexture, roomWall, roomWall);
	glPopMatrix();/////////////////////////////////////////////////B 1
	glPushMatrix();//////////////////////////////////////////////B 1
	glTranslated(-60, 0, 0);
	primitiveDrawer.drawBuilding(5, 5, 20, 25, doorTexture, roomWall, roomWall);
	glPopMatrix();/////////////////////////////////////////////////B 1
	glPushMatrix();//////////////////////////////////////////////B 2
	glTranslated(-90, 0, 0);
	primitiveDrawer.drawBuilding(5, 5, 20, 25, doorTexture, roomWall, roomWall);
	glPopMatrix();/////////////////////////////////////////////////B 2
	glPushMatrix();//////////////////////////////////////////////B 3
	glTranslated(-120, 0, 0);
	primitiveDrawer.drawBuilding(5, 5, 20, 25, doorTexture, roomWall, roomWall);
	glPopMatrix();/////////////////////////////////////////////////B 3
	glPushMatrix();//////////////////////////////////////////////second corner 
	glTranslated(-160, 0, 20);
	glRotated(30, 0, 1, 0);
	primitiveDrawer.drawBuilding(5, 8, 20, 40, build2, build2, build2);
	glPopMatrix();/////////////////////////////////////////////////seconed corner
	glPopMatrix();/////////////////////////////////////////////////////////////BUILDINGS
	
	
	
	glPushMatrix();////////////////////////////////////////////////////////////////////////ppp
	glTranslated(-90, -10.4, 128);

	primitiveDrawer.drawRectPrismw(200, 24.9, 1, floorVertex3, sidewalk);


	glPopMatrix();////////////////////////////////////////////////////////////////////////ppp



	glPushMatrix();////////////////////////////////////////////////////////////////////////side walk mall
	glTranslated(-35, -11,60);
	float frontsideWalk[] = { 27.0f, 7.11f, -38.0f };

	primitiveDrawer.drawRectPrismw(90, 21, 0.9, frontsideWalk, sidewalk);
	glPushMatrix();///////////////////////////////////////////////////////////////////////left walk mall
	glTranslated(-10, 0, 0);
	glRotated(90,0,1,0);
	glTranslated(20, 0, 70);
	float leftsideWalk[] = { 18.0f, 7.11f, -33.0f };
	primitiveDrawer.drawRectPrismw(82, 10, 0.9, leftsideWalk, sidewalk);
	glPopMatrix();///////////////////////////////////////////////////////////////////////left walk mall END
	
	
	glPushMatrix();///////////////////////////////////////////////////////////////////////right walk mall
	glTranslated(-10, 0, 0);
	glRotated(90, 0, 1, 0);
	glTranslated(20, 0, 70);
	float rightsideWalk[] = { 18.0f, 7.11f, 67.0f };
	primitiveDrawer.drawRectPrismw(82, 10, 0.9, rightsideWalk, sidewalk);
	
	glPopMatrix();///////////////////////////////////////////////////////////////////////right walk mall END
	
	glPopMatrix();////////////////////////////////////////////////////////////////////////side walk mall
	glPushMatrix();///////////////////////////////////////////////////////////////////////parking
	glTranslated(-18, 0, -4.6);
	glRotated(180, 0, 1, 0);
	float parking[] = { 0.0f, -3.7f, 0.0f };

	primitiveDrawer.drawRectPrismw(18, 3, 0.9, parking, sidewalk);
	glTranslated(0, 0, 11);
	primitiveDrawer.drawRectPrismw(18, 3, 0.9, parking, sidewalk);
	glTranslated(0, 0, 11);
	primitiveDrawer.drawRectPrismw(18, 3, 0.9, parking, sidewalk);
	glTranslated(0, 0, 11);
	primitiveDrawer.drawRectPrismw(18, 3, 0.9, parking, sidewalk);
	glTranslated(0, 0, 11);
	primitiveDrawer.drawRectPrismw(18, 3, 0.9, parking, sidewalk);
	glTranslated(0, 0, 11);
	primitiveDrawer.drawRectPrismw(18, 3, 0.9, parking, sidewalk);

	glPopMatrix();/////////////////////////////////////////////////////////////////////parking
	
	glPushMatrix();///////////////////////////////////////////////////////////////////////cars models
	glTranslated(-50, -3.1, 30.5);
	//glColor3ub(0, 100, 0);
	myModel.Draw(3.0f);
	glTranslated(0, 0, -11);
	myModel.Draw(3.0f);
	glTranslated(0, 0, -11);
	myModel.Draw(3.0f);
	glTranslated(0, 0, -11);
	myModel.Draw(3.0f);
	glTranslated(0, 0, -11);
	myModel.Draw(3.0f);

	glPopMatrix();/////////////////////////////////////////////////////////////////////cars
	
	glPushMatrix();///////////////////////////////////////////////////////////////////////road
	glTranslated(-60, 0, 20);
	glRotated(270, 0, 1, 0);
	primitiveDrawer.drawRectPrismz(200, 50, 0.64, parking, road);
	glTranslated(-34, 0, -24);
	primitiveDrawer.drawRectPrismz(18, 11, 0.64, parking, road);
	glTranslated(-11, 0, 0);
	primitiveDrawer.drawRectPrismz(18, 11, 0.64, parking, road);
	glTranslated(-11, 0, 0);
	primitiveDrawer.drawRectPrismz(18, 11, 0.64, parking, road);
	glTranslated(-11, 0, 0);
	primitiveDrawer.drawRectPrismz(18, 11, 0.64, parking, road);
	glTranslated(-11, 0, 0);
	primitiveDrawer.drawRectPrismz(18, 11, 0.64, parking, road);
	glTranslated(80, -0.01, 32);
	glRotated(90, 0, 1, 0);
	primitiveDrawer.drawRectPrismz(79, 62, 0.64, parking, road);

	glPopMatrix();/////////////////////////////////////////////////////////////////////road
	glPushMatrix();///////////////////////////////////////////////////////////////GARDEN
	glTranslated(121, -3, 0);
	float ver[] = { -32.0f, -0.4f, 5.0f };
	primitiveDrawer.drawRectPrismw(60, 60, 0.7, ver, park);
	glPushMatrix();
	glTranslated(0, 0, -60);
	primitiveDrawer.drawRectPrismw(60, 7, 3, ver, roomWall);
	glPopMatrix();
	bigTree.Draw(2.0f);
	
	
	glPushMatrix();
	glTranslated(0, 0.3, -45);
	primitiveDrawer.drawPool(15.0f, 22.0f, 3.0f, 2.5f, 60, black, water2);
	glPopMatrix();
	
	
	//vase.Draw(4.0);
	glTranslated(0, 0, -10);
	glColor3ub(124, 252, 0);
	grass.Draw(1.0);
	glTranslated(-12, 0, -15);
	grass.Draw(0.5);
	glTranslated(0, 0, -15);
	grass.Draw(0.5);
	glTranslated(0, 0, -15);
	grass.Draw(0.5);
	glPushMatrix();////////////////////////////////////////back fence
	glColor3ub(0, 0, 0);
	glTranslated(-20,2.5,-3);
	//glRotated(90, 0, 1, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(5, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glPopMatrix();////////////////////////////////////////back fence
	glPushMatrix();////////////////////////////////////////left fence
	glTranslated(-20, 2, -3);
	glRotated(-90, 0, 1, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 5.8f, 10.0f);
	glTranslated(-22, -3, -3);
	float parkwa[] = { -41.98f, 0.0f, 4.0f };
	primitiveDrawer.drawRectPrismw(68, 3, 3.7, parkwa, roomWall);

	glPopMatrix();////////////////////////////////////////left fence
	glPushMatrix();////////////////////////////////////////////front
	glTranslated(-21, 0, 64);
	float parkFwa[] = { 0.0f, 0.0f, 0.0f };/////////////////////////right front
	primitiveDrawer.drawRectPrismw(22, 3, 2.7, parkFwa, roomWall);
	primitiveDrawer.drawSplittedDoor(13, 12, 1.18, 22.2, 0, -2, garden, oldWood);
	float parkF2wa[] = { 35.2f, 0.0f, 0.0f };////////////////////////Left front
	primitiveDrawer.drawRectPrismw(22, 3, 2.7, parkF2wa, roomWall);
	glTranslated(2, 2.5, -1.5);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(10, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(23, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glTranslated(32, 0, 0);
	primitiveDrawer.drawFence(10.0f, 9.8f, 10.0f);
	glPopMatrix();/////////////////////////////////////////front
	//glTranslated(0, 0, -5);
	glPopMatrix();////////////////////////////////////////////////////////////////GARDEN
	airCraft.Draw(1.0);
	glGetError();
	glutPostRedisplay();
	glutSwapBuffers();
}

//initialize some variables
void init()
{
	// Lighting setup
	glShadeModel(GL_SMOOTH);    // Enable smooth shading
	glEnable(GL_LIGHTING);      // Enable lighting
	glEnable(GL_LIGHT1);        // Enable light source 1

	// Set up light properties
	float Lightpos[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Light position (x, y, z, w)
	float Lightdiff[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Diffuse light color
	float Lightspec[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Specular light color
	float Lightamb[] = { 0.2f, 0.2f, 0.2f, 1.0f };  // Ambient light color

	glLightfv(GL_LIGHT1, GL_POSITION, Lightpos);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, Lightdiff);
	glLightfv(GL_LIGHT1, GL_SPECULAR, Lightspec);
	glLightfv(GL_LIGHT1, GL_AMBIENT, Lightamb);

	// Set up material properties
	float Matamb[] = { 1.0f, 1.0f, 1.0f, 1.0f };    // Material ambient color
	float Matspec[] = { 1.0f, 1.0f, 1.0f, 1.0f };   // Material specular color

	glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, Matamb);
	glMaterialfv(GL_FRONT, GL_SPECULAR, Matspec);
	glMateriali(GL_FRONT, GL_SHININESS, 128);

	glEnable(GL_COLOR_MATERIAL); // Enable color tracking for materials
	glEnable(GL_DEPTH_TEST);	//zbuffer
	g_background.r = 0;
	g_background.g = 0;
	g_background.b = 0;
	glClearColor(g_background.r, g_background.g, g_background.b, 1.0);
	menucreate();
	doorTexture.loadTexture("C:\\Users\\alayham\\Downloads\\building.jpg");
	wallTexture.loadTexture("C:\\Users\\alayham\\Downloads\\merbel.jpg");
	build2.loadTexture("C:\\Users\\alayham\\Downloads\\build1.png");
	roomWall.loadTexture("C:\\Users\\alayham\\Downloads\\w.jpg");
	roomWall4.loadTexture("C:\\Users\\alayham\\Downloads\\wall.jpg");
	groundTexture.loadTexture("C:\\Users\\alayham\\Downloads\\r.jpg");
	bath.loadTexture("C:\\Users\\alayham\\Downloads\\bath.jpg");
	tablet.loadTexture("C:\\Users\\alayham\\Downloads\\table.jpg");
	sink.loadTexture("C:\\Users\\alayham\\Downloads\\sink.jpg");
	fan.loadTexture("C:\\Users\\alayham\\Downloads\\fan3.jpg");
	sidewalk.loadTexture("C:\\Users\\alayham\\Downloads\\conc.jpg");
	oldWood.loadTexture("C:\\Users\\alayham\\Downloads\\old-wood.jpg");
	park.loadTexture("C:\\Users\\alayham\\Downloads\\photo-ground-texture-pattern.jpg");
	frontmall.loadTexture("C:\\Users\\alayham\\Downloads\\front.jpg");
	resturantLogo.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\resturant logo.png");
	mirrorTexture.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\mirror.jpg");
	baseTexture.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\gold.jpg");
	furLogo.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\rightleft.jpg");
	picLogo.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\rightright.jpg");
	pes1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\screens.png");
	sofa.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\sofa1.jpg");
	black.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\dark.jpg");
	ps4.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\ps4.jpg");
	keyBord.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\Mac Keyboard.jpg");
	lapScreen1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\lapScreen.jpg");
	lapScreen2.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\lapScreen 2.jpg");
	realMadrid.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\qusay\\reall.jpg");
	bookTexture0.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\BookTexture 0.jpg");
	bookTexture1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\BookTexture 1.jpg");
	bookTexture2.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\BookTexture 2.jpg");
	bookTexture3.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\BookTexture 3.jpg");
	bookTexture4.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\BookTexture 4.jpg");
	bookTexture5.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\BookTexture 5.jpg");
	// Rug Texture : Top + Side
	topTexture.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\topSide.jpg");
	sideTexture.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\topSide.jpg");
	// Panel Texture :
	panelTexture1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\wallPanel 1.jpg");
	panelTexture2.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\wallPanel 2.jpg");
	pianoTexture.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\qqq.jpg");
	pianoKeyTexture.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\luna\\OIP (5).jpg");
	ground1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\gray-white.jpg");
	ground2.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\gray-marble.jpg");
	logo1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\HP.jpg");
	logo2.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\ps.jpg");
	logo3.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\book.jpg");
	logo4.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\yam.jpg");
	//food.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\521.jpg");
	//wallout.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\wallOut.jpg");
	//door22.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\door22.jpg");
	//water2.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\water.webp");
	//floor1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\roof.jpg");
	/*p1.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p1.jpg");
	p2.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p2.jpg");
	p3.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p3.jpg");
	p4.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p4.jpg");
	p5.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p5.jpg");
	p6.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p6.jpg");
	p7.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p7.jpg");

	p8.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p8.jpg");
	p9.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\p9.jpg");*/
	//restRoof.loadTexture("C:\\Users\\alayham\\Downloads\\mall\\stone-texture.jpg");
	road.loadTexture("C:\\Users\\alayham\\Downloads\\road.jpg");
	stairs.loadTexture("C:\\Users\\alayham\\Downloads\\merbel.jpg");
	skyBox.loadSkyBox(
		"C:\\Users\\alayham\\Downloads\\back.bmp",
		"C:\\Users\\alayham\\Downloads\\front.bmp",
		"C:\\Users\\alayham\\Downloads\\left.bmp",
		"C:\\Users\\alayham\\Downloads\\right.bmp",
		"C:\\Users\\alayham\\Downloads\\up.bmp",
		"C:\\Users\\alayham\\Downloads\\down.bmp"
	);
	myModel.Load((char *)"C:\\Users\\alayham\\Desktop\\Car.3ds\\car.3ds");
	bigTree.Load((char*)"C:\\Users\\alayham\\Downloads\\tree\\tree1_3ds\\Tree1.3ds");
	grass.Load((char*)"C:\\Users\\alayham\\Downloads\\grass-block\\grass-block.3DS");
	smallTree.Load((char*)"C:\\Users\\alayham\\Downloads\\Plant.3ds");
	//vase.Load((char*)"C:\\Users\\alayham\\Desktop\\p303.3DS");
	tableRes.Load((char*)"C:\\Users\\alayham\\Desktop\\DesignChair1.3ds");
	//airCraft.Load((char*)"C:\\Users\\alayham\\Downloads\\plane\\E 45 Aircraft_3ds.3ds");
	if (glGetError() != GL_NO_ERROR) {
		std::cerr << "OpenGL error occurred during initialization!" << std::endl;
	}
}

//function to call when the window is resized
void reshape(int w, int h)
{
	g_iHeight = h;
	g_iWidth = w;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.f, (float)w / (float)h, g_fNear, g_fFar);
	glMatrixMode(GL_MODELVIEW);
}
//key press method. When ESC is pressed (exit) and when space is pressed (camera)
void keyboard(unsigned char key, int x, int y)
{
	if (key == '9') {
		audioManager.play();
	}
	else if (key == '8') {
		audioManager.stop();
	}
	// Update light position based on key presses
	// Adjust light radius
	if (key == 'r' || key == 'R') lightRadius += 4.1f;
	if (key == 'f' || key == 'F') lightRadius -= 0.1f;

	// Adjust light speed
	if (key == 't' || key == 'T') lightSpeed += 0.0001f;
	if (key == 'g' || key == 'G') lightSpeed -= 0.0001f;

	// Adjust light height
	if (key == 'y' || key == 'Y') lightHeight += 4.1f;
	if (key == 'h' || key == 'H') lightHeight -= 4.1f;

	if (active) { water += 0.1; }
	if (key == 27)	//esc
	{
		exit(0);
	}
	if (g_key['q'])	//esc
	{
		a2 -= 0.01;
		if (garden >= -120)
			garden -= 0.9;
		if(a>=-120)
		a -= 0.9;
	}
	if (g_key['e'])	//esc
	{
		if (garden <= 90)
			garden += 0.9;
		a2 += 0.01;
		if(a<=160)
		a += 0.9;
	}
	if (key == ' ') {	//space
		g_fps_mode = !g_fps_mode;

		if (g_fps_mode) {
			glutSetCursor(GLUT_CURSOR_NONE);
			glutWarpPointer(g_iWidth / 2, g_iHeight / 2);
		}
		else {
			glutSetCursor(GLUT_CURSOR_LEFT_ARROW);
		}
	}

	if (glutGetModifiers() == GLUT_ACTIVE_SHIFT) {
		g_shift_down = true;
	}
	else {
		g_shift_down = false;
	}

	g_key[key] = true;
}

//inactive keys
void keyboardup(unsigned char key, int x, int y)
{
	g_key[key] = false;
}

//call the display function on idle time
void idle()
{
	display();
}

//camera related function: timer, mouse and mouse motion
void timer(int value)
{
	if (g_fps_mode) {
		if (g_key['w'] || g_key['W']) {
			g_camera.Move(g_translation_speed);
		}
		else if (g_key['s'] || g_key['S']) {
			g_camera.Move(-g_translation_speed);
		}
		else if (g_key['a'] || g_key['A']) {
			g_camera.Strafe(g_translation_speed);
		}
		else if (g_key['d'] || g_key['D']) {
			g_camera.Strafe(-g_translation_speed);
		}
		else if (g_mouse_left_down) {
			g_camera.Fly(-g_translation_speed);
		}
		else if (g_mouse_right_down) {
			g_camera.Fly(g_translation_speed);
		}
	}

	glutTimerFunc(1, timer, 0);	//call the timer again each 1 millisecond
}

void mouse(int button, int state, int x, int y)
{
	if (state == GLUT_DOWN) {
		if (button == GLUT_LEFT_BUTTON) {
			g_mouse_left_down = true;
		}
		else if (button == GLUT_RIGHT_BUTTON) {
			g_mouse_right_down = true;
		}
	}
	else if (state == GLUT_UP) {
		if (button == GLUT_LEFT_BUTTON) {
			g_mouse_left_down = false;
		}
		else if (button == GLUT_RIGHT_BUTTON) {
			g_mouse_right_down = false;
		}
	}
}

void mousemotion(int x, int y)
{
	// This variable is hack to stop glutWarpPointer from triggering an event callback to Mouse(...)
	// This avoids it being called recursively and hanging up the event loop
	static bool just_warped = false;

	if (just_warped) {
		just_warped = false;
		return;
	}

	if (g_fps_mode) {
		int dx = x - g_iWidth / 2;
		int dy = y - g_iHeight / 2;

		if (dx) {
			g_camera.RotateYaw(g_rotation_speed * dx);
		}

		if (dy) {
			g_camera.RotatePitch(g_rotation_speed * dy);
		}

		glutWarpPointer(g_iWidth / 2, g_iHeight / 2);

		just_warped = true;
	}
}
