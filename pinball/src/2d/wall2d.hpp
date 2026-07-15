/*
 * Description: 2d Wall Object hpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-29
 */

#ifndef SRC_2D_WALL2D_HPP_
#define SRC_2D_WALL2D_HPP_

#include <GL/glut.h>
#include "shape2d.hpp"
#include <math.h>

class Wall2d: public Shape2d {
public:
	Wall2d();
	void reset();
	void draw();
	void addvertex(GLfloat px, GLfloat py);
	void addvertices(GLint a, GLfloat verticelist[MAXSIZE][2]);
	void changeColor(GLfloat r1, GLfloat g1, GLfloat b1);
};

#endif /* SRC_2D_WALL2D_HPP_ */
