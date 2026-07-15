/*
 * Description: 2d Circle Object hpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-28
 */

#ifndef SRC_CIRCLE_HPP_
#define SRC_CIRCLE_HPP_

#include <GL/glut.h>
#include "shape2d.hpp"
#include <math.h>
#include <algorithm>

class Circle: public Shape2d {
public:
	Circle(GLdouble);
	void draw();
	void reset_ball();
	bool is_touching(GLfloat n, GLfloat list[MAXSIZE][3], GLfloat fix[2],
			GLfloat r2);
	void changeColor(GLfloat r1, GLfloat g1, GLfloat b1);
};

#endif /* SRC_CIRCLE_HPP_ */
