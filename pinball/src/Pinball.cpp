/*
 -------------------------------------
 File:    Pinball.cpp
 Project: Pinball
 Main file
 -------------------------------------
 Author:  Juan Larrota Bernal
 ID:      169039970
 Email:   larr9970@mylaurier.ca
 Version  2024-11-28
 -------------------------------------
 */

#include <windows.h>
#include <mmsystem.h>

#include <GL/glew.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "GL/glaux.h"
#include <time.h>
#include "GL/glext.h"

#include "pixmap/RGBpixmap.h"

#include "2d/world2d.hpp"

#include <iostream>
#include <sstream>
#include <iomanip>

GLint winWidth = 800, winHeight = 800; // window parameters

RGBpixmap pix[1]; /* pixmaps for 1 textures */

bool paused = true;
GLfloat speed = 0;  // for clock
int oldTime = clock(), newTime; // for clock

//using std::string;
using std::cout;
using std::endl;
using std::ends;

World2d my2DWorld;

bool flipped1 = false;
bool flipped2 = false;
bool lost = false;

GLint score = 0;
char buffer[256];

void init(void) {
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_BLEND);
	glClearColor(0.0, 0.0, 0.0, 1.0);

	pix[0].readBMPFile("texture/pinball.bmp");
	pix[0].setTexture(0);

}

void set2DView(GLfloat left, GLfloat right, GLfloat bottom, GLfloat top) {
	glClear(GL_COLOR_BUFFER_BIT);
	glLoadIdentity();
	glMatrixMode(GL_PROJECTION);
	gluOrtho2D(left, right, bottom, top);
	glClearColor(0.0, 0.0, 0.0, 1.0);
	glColor4f(1, 1, 1, 1);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 0);
	glBegin(GL_POLYGON);
	glTexCoord2f(0.0, 0.0);
	glVertex2f(-225, -375);
	glTexCoord2f(1.0, 0.0);
	glVertex2f(225, -375);
	glTexCoord2f(1.0, 1.0);
	glVertex2f(225, 400);
	glTexCoord2f(0.0, 1.0);
	glVertex2f(-225, 400);
	glEnd();
	glDisable(GL_TEXTURE_2D);
}

void drawPause() {
	glColor4f(0, 0, 0, 0.5);
	glBegin(GL_POLYGON);
	glVertex2f(-winWidth / 2, -winHeight / 2);
	glVertex2f(winWidth / 2, -winHeight / 2);
	glVertex2f(winWidth / 2, winHeight / 2);
	glVertex2f(-winWidth / 2, winHeight / 2);
	glEnd();
}

void drawString(const char *str, GLfloat x, GLfloat y) {

	glRasterPos2i(x, y);       // place text position

	// loop all characters in the string
	while (*str) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *str);
		++str;
	}
}

void display(void) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//gluOrtho2D(-20, 20, -20, 20);
	set2DView(-winWidth / 2, winWidth / 2, -winHeight / 2, winHeight / 2);
	my2DWorld.draw();
	if (paused) {
		drawPause();
	}

	glPushMatrix();                     // save current projection matrix
	glLoadIdentity();                   // reset projection matrix
	gluOrtho2D(0, winWidth, 0, winHeight);
	glColor4f(1, 1, 1, 1);          // set text color
	sprintf(buffer, "Score: %d", score);
	drawString(buffer, winWidth - 150, winHeight - 300);

	sprintf(buffer, "Press j and k");
	drawString(buffer, 10, winHeight - 300);
	sprintf(buffer, "for flippers");
	drawString(buffer, 10, winHeight - 320);

	sprintf(buffer, "Press p for");
	drawString(buffer, 10, winHeight - 200);
	sprintf(buffer, "pause / unpause");
	drawString(buffer, 10, winHeight - 220);

	sprintf(buffer, "Press r to");
	drawString(buffer, 10, winHeight - 400);
	sprintf(buffer, "reset");
	drawString(buffer, 10, winHeight - 420);

	if (paused) {
		if (lost) {
			sprintf(buffer, "YOU LOSE");
		} else {
			sprintf(buffer, "PAUSED");
		}
		drawString(buffer, winWidth / 2 - 40, winHeight / 2);
	}

	glColor4f(0.5, 1, 0.5, 1);
	sprintf(buffer, "Green = 50");
	drawString(buffer, 10, winHeight - 500);
	glColor4f(0.5, 0.5, 1, 1);
	sprintf(buffer, "Blue = 100");
	drawString(buffer, 10, winHeight - 520);
	glColor4f(1, 0.5, 0.5, 1);
	sprintf(buffer, "Red = 500");
	drawString(buffer, 10, winHeight - 540);

	glPopMatrix();
	glFlush();
	glutSwapBuffers();
}

void winReshapeFcn(GLint newWidth, GLint newHeight) {
	glViewport(0, 0, newWidth, newHeight);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	winWidth = newWidth;
	winHeight = newHeight;
}

void move() {
	GLfloat controlled_speed = 0.1;
	newTime = clock();
	speed = (newTime - oldTime) * controlled_speed;
	oldTime = newTime;
	glutPostRedisplay();
}

void mouseActionFnc(int button, int state, int xMouse, int yMouse) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		//my2DWorld.searchById(1)->translate(0, 1);
	}
}

void keyboardActionFnc(unsigned char key, int x, int y) {
	switch (key) {
	case 'J':
	case 'j':
		flipped1 = true;
		/*PlaySound((LPCSTR) "flinger.wav", NULL,
		 SND_FILENAME | SND_ASYNC);*/
		break;
	case 'K':
	case 'k':
		flipped2 = true;
		/*PlaySound((LPCSTR) "flinger2.wav", NULL,
		 SND_FILENAME | SND_ASYNC);*/
		break;
	case 'P':
	case 'p':
		if (paused) {
			oldTime = clock();
			paused = false;
			glutIdleFunc(move);
		} else {
			glutIdleFunc(NULL);
			paused = true;
		}
		break;
	case 'R':
	case 'r':
		my2DWorld.reset();
		oldTime = clock();
		paused = false;
		lost = false;
		score = 0;
		glutIdleFunc(move);
		break;
	}
}

void keyboardUpActionFnc(unsigned char key, int x, int y) {
	switch (key) {
	case 'J':
	case 'j':
		flipped1 = false;
		break;
	case 'K':
	case 'k':
		flipped2 = false;
		break;
	}
}

int main(int argc, char** argv) {
	setvbuf(stdout, NULL, _IONBF, 0);
	setvbuf(stderr, NULL, _IONBF, 0);
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowPosition(300, 0);
	glutInitWindowSize(winWidth, winHeight);
	glutCreateWindow("Pinball (Juan Larrota Bernal)");
	glutSetKeyRepeat(GLUT_KEY_REPEAT_OFF);
	glewInit();
	init();
	glutDisplayFunc(display);
	glutMouseFunc(mouseActionFnc);
	glutKeyboardFunc(keyboardActionFnc);
	glutKeyboardUpFunc(keyboardUpActionFnc);
	glutIdleFunc(NULL);
	glutMainLoop();
	return 0;
}
