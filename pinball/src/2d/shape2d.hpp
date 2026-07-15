/*
 * Description: 2d Shape hpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-28
 */

#ifndef SRC_2D_SHAPE2D_HPP_
#define SRC_2D_SHAPE2D_HPP_

#include <GL/glut.h>
#include <stdlib.h>
#include <iostream>
#include <math.h>
#include <stdio.h>

#define MAXSIZE 100

using namespace std;

class Shape2d {
protected:
	GLfloat r, g, b;
	GLdouble x, y; // x, y positions
	GLfloat s; // scale factor
	GLint id; // used to identify object
	GLdouble sx, sy; // object speed/velocity
	GLdouble ax, ay; // object acceleration
public:
	GLfloat rotatelist[MAXSIZE][3]; //only used for flippers
	GLfloat vertices[MAXSIZE][3]; // array of vertices
	GLint nvertices; // number of points

	Shape2d(); // constructor
	virtual ~Shape2d(); //destructor

	void rotatePoints(GLfloat opx, GLfloat opy, GLfloat *px, GLfloat *py,
			GLfloat theta); // rotate point 2 with pivot point 1

	void setScale(GLfloat x); // set scale factor
	void scaleChange(GLfloat x); //change scale
	GLfloat getScale();
	GLfloat getVelocityX();
	GLfloat getVelocityY();
	void change_speed(GLdouble vx, GLdouble vy);
	void reset_speed();
	void set_normal(GLfloat nx, GLfloat ny);

	bool DoPointsOverlap(GLfloat a, GLfloat b, GLfloat radius, GLfloat c,
			GLfloat d, GLfloat r2);
	bool line_touch(GLfloat a, GLfloat b, GLfloat c, GLfloat d, GLfloat x,
			GLfloat y, GLdouble radius, GLfloat fix[2], GLfloat r2);

	void move(GLfloat speed);
	void move_normal(GLfloat speed, GLfloat fix[2], GLfloat r2);
	void move_normal_up(GLfloat speed, GLfloat fix[2], GLfloat r2,
			Shape2d *flipper);
	void move_normal_down(GLfloat speed, GLfloat fix[2], GLfloat r2,
			Shape2d *flipper);
	GLfloat getheight();
	void setId(GLint id);
	GLint getId();

	void translate(GLfloat tx, GLfloat ty); // translate function

	void reset();
	virtual void reset_ball() {
		return;
	}
	virtual void draw() = 0;
	virtual bool is_touching(GLfloat n, GLfloat list[MAXSIZE][3],
			GLfloat fix[2], GLfloat r2) {
		return false;
	}
	virtual void flip(GLfloat speed, bool raise) {
		return;
	}
	virtual bool is_flipping() {
		return false;
	}
	virtual void startrotation() {
		return;
	}
	virtual int getCounter() {
		return 0;
	}
	virtual void changeColor(GLfloat r, GLfloat g, GLfloat b) {
		return;
	}
};

#endif /* SRC_2D_SHAPE2D_HPP_ */
