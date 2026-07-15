/*
 * Description: 2d Wall Object cpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-29
 */

#include "wall2d.hpp"

Wall2d::Wall2d() {
	r = 0.5;
	g = 0.5;
	b = 0.5;
	s = 12;
}

void Wall2d::reset() {
	nvertices = 0;
	x = 0, y = 0;
	s = 12;
	sx = 0;
	sy = 0;
}

void Wall2d::addvertex(GLfloat tx, GLfloat ty) {
	vertices[nvertices][0] = tx;
	vertices[nvertices][1] = ty;
	vertices[nvertices][2] = 0;
	nvertices++;
}

void Wall2d::addvertices(GLint a, GLfloat verticelist[MAXSIZE][2]) {
	for (int i = 0; i < a; i++) {
		vertices[nvertices][0] = verticelist[i][0];
		vertices[nvertices][1] = verticelist[i][1];
		vertices[nvertices][2] = 0;
		nvertices++;
	}
}

void cornerPlotPointsFill(GLdouble xc, GLdouble yc, GLdouble x, GLdouble y) {
	glLineWidth(2.0);
	glBegin(GL_LINES);
	glVertex3i(xc - x, yc + y, 0);
	glVertex3i(xc + x, yc + y, 0);
	glVertex3i(xc - x, yc - y, 0);
	glVertex3i(xc + x, yc - y, 0);
	glVertex3i(xc - y, yc + x, 0);
	glVertex3i(xc + y, yc + x, 0);
	glVertex3i(xc - y, yc - x, 0);
	glVertex3i(xc + y, yc - x, 0);
	glEnd();
}

void cornerMidpointFill(GLdouble xc, GLdouble yc, GLdouble r) {
	GLdouble p = 1 - r; // Initial value of midpoint parameter.
	GLdouble x = 0, y = r; // Set coordinates for top point of circle.
	/* Plot the initial point in each circle quadrant. */
	cornerPlotPointsFill(xc, yc, x, y);
	while (x < y) {
		x++;
		if (p < 0)
			p += 2 * x + 1;
		else {
			y--;
			p += 2 * (x - y) + 1;
		}
		cornerPlotPointsFill(xc, yc, x, y);
	}
}

void Wall2d::changeColor(GLfloat r1, GLfloat g1, GLfloat b1) {
	r = r1;
	g = g1;
	b = b1;
}

void Wall2d::draw() {
	glPushMatrix();
	glColor3f(r, g, b);
	glBegin(GL_POLYGON);
	int j = 0;
	for (int i = 0; i < nvertices; i++) {
		if (i + 1 == nvertices) {
			j = 0;
		} else {
			j = i + 1;
		}
		GLfloat nx = -(vertices[j][1] - vertices[i][1]);
		GLfloat ny = (vertices[j][0] - vertices[i][0]);
		GLfloat d = sqrt(nx * nx + ny * ny);
		nx /= d;
		ny /= d;
		glVertex3f(vertices[i][0] - nx * s, vertices[i][1] - ny * s, 0);
		glVertex3f(vertices[j][0] - nx * s, vertices[j][1] - ny * s, 0);
	}
	glEnd();
	for (int i = 0; i < nvertices; i++) {
		cornerMidpointFill(vertices[i][0], vertices[i][1], s - 1);
	}
}
