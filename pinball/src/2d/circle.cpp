/*
 * Description: 2d Circle cpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-28
 */

#include "circle.hpp"

Circle::Circle(GLdouble size) {
	s = size;
	r = 1;
	g = 1;
	b = 1;
	reset_ball();
}

void Circle::reset_ball() {
	sx = -(5 + rand() % (8 - 5 + 1));
}

void circlePlotPointsFill(GLdouble xc, GLdouble yc, GLdouble x, GLdouble y) {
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

void circleMidpointFill(GLdouble xc, GLdouble yc, GLdouble r) {
	GLdouble p = 1 - r; // Initial value of midpoint parameter.
	GLdouble x = 0, y = r; // Set coordinates for top point of circle.
	/* Plot the initial point in each circle quadrant. */
	circlePlotPointsFill(xc, yc, x, y);
	while (x < y) {
		x++;
		if (p < 0)
			p += 2 * x + 1;
		else {
			y--;
			p += 2 * (x - y) + 1;
		}
		circlePlotPointsFill(xc, yc, x, y);
	}
}

void Circle::draw() {
	glPushMatrix();

	glColor3f(r, g, b);
	circleMidpointFill(x, y, (s));
}

/*bool DoCirclePointsOverlap(GLfloat a, GLfloat b, GLfloat radius, GLfloat c,
 GLfloat d, GLfloat r2) {
 return fabs((a - c) * (a - c) + (b - d) * (b - d))
 < (radius + r2) * (radius + r2);

 }*/

/*bool line_touch(GLfloat a, GLfloat b, GLfloat c, GLfloat d, GLfloat x,
 GLfloat y, GLdouble radius, GLfloat fix[2], GLfloat r2) {
 //are the points colliding?
 fix[0] = 0;
 fix[1] = 0;
 if (DoPointsOverlap(a, b, radius, x, y, r2)) {
 fix[0] = a;
 fix[1] = b;
 return true;
 }
 if (DoPointsOverlap(c, d, radius, x, y, r2)) {
 fix[0] = c;
 fix[1] = d;
 return true;
 }

 GLfloat la = c - a;
 GLfloat lb = d - b;
 GLfloat lc = x - a;
 GLfloat ld = y - b;
 GLfloat len = (la * la) + (lb * lb); // length of line
 GLfloat zero = 0.00;
 GLfloat dot = max(zero, (min(len, (la * lc + ld * lb)))) / len; //dot product of line and circle
 GLfloat cx = a + (dot * la);
 GLfloat cy = b + (dot * lb); //closest point on the line

 la = sqrt((a - cx) * (a - cx) + (b - cy) * (b - cy));
 lb = sqrt((c - cx) * (c - cx) + (d - cy) * (d - cy));
 len = sqrt((a - c) * (a - c) + (b - d) * (b - d)); // checking if point is actually on the line
 if (la + lb >= (len - 0.1) && la + lb <= (len + 0.1)) {
 if (DoCirclePointsOverlap(cx, cy, radius, x, y, r2)) {
 fix[0] = cx; // to put circle back into outside
 fix[1] = cy;
 la = x - cx;
 lb = y - cy;
 len = sqrt((la * la) + (lb * lb)); //distance to closest point

 if (len <= radius + r2) {
 return true;
 }
 }
 }
 return false;
 }*/

bool Circle::is_touching(GLfloat n, GLfloat list[MAXSIZE][3], GLfloat fix[2],
		GLfloat r2) {
	for (int i = 0; i < n; i++) {
		GLfloat a = list[i][0]; //current point
		GLfloat b = list[i][1];
		GLfloat c = 0;
		GLfloat d = 0;
		// other point to complete line
		if (i + 1 == n) {
			c = list[0][0];
			d = list[0][1];
		} else {
			c = list[i + 1][0];
			d = list[i + 1][1];
		}
		if (line_touch(a, b, c, d, x, y, s, fix, r2)) {
			return true;
		}

	}
	return false;
}

void Circle::changeColor(GLfloat r1, GLfloat g1, GLfloat b1) {
	r = r1;
	g = g1;
	b = b1;
}
