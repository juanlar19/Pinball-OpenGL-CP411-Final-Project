/*
 * Description: 2d Shape cpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-28
 */

#include "shape2d.hpp"
#include <stdio.h>

using namespace std;

Shape2d::Shape2d() {
	nvertices = 0;
	reset();
}

Shape2d::~Shape2d() {
}
;

void Shape2d::reset() {
	x = 0, y = 0;
	s = 1;
	sx = 0;
	sy = 0;
	ax = 0;
	ay = 0;
}

void Shape2d::rotatePoints(GLfloat opx, GLfloat opy, GLfloat *px, GLfloat *py,
		GLfloat theta) {
	GLfloat ct = cos(theta);
	GLfloat st = sin(theta);
	GLfloat ox = *px - opx;
	GLfloat oy = *py - opy;
	*px = opx + ct * ox - st * oy;
	*py = opy + st * ox + ct * oy;
}

void Shape2d::translate(GLfloat tx, GLfloat ty) {
	x += tx;
	y += ty;
}

void Shape2d::set_normal(GLfloat nx, GLfloat ny) {

}

void Shape2d::setScale(GLfloat x) {
	s = x;
}

void Shape2d::scaleChange(GLfloat x) {
	s += x;
}

GLfloat Shape2d::getScale() {
	return s;
}

GLfloat Shape2d::getVelocityX() {
	return sx;
}

GLfloat Shape2d::getVelocityY() {
	return sy;
}

void Shape2d::change_speed(GLdouble vx, GLdouble vy) {
	sx += vx;
	sy += vy;
}

void Shape2d::reset_speed() {
	sx = 0;
	sy = 0;
}

bool Shape2d::DoPointsOverlap(GLfloat a, GLfloat b, GLfloat radius, GLfloat c,
		GLfloat d, GLfloat r2) {
	return fabs((a - c) * (a - c) + (b - d) * (b - d))
			< (radius + r2) * (radius + r2);
}

bool Shape2d::line_touch(GLfloat a, GLfloat b, GLfloat c, GLfloat d, GLfloat x,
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
		if (DoPointsOverlap(cx, cy, radius, x, y, r2)) {
			fix[0] = cx; // x of closest point
			fix[1] = cy; // y of closest point
			la = x - cx;
			lb = y - cy;
			len = sqrt((la * la) + (lb * lb)); //distance to closest point

			if (len <= radius + r2) {
				return true;
			}
		}
	}
	return false;
}

void Shape2d::move(GLfloat speed) {

	ax = -sx * 0.001;
	ay = -sy * -0.001 + -0.098 / 2;
	sx += ax * speed;
	sy += ay * speed;
	x += sx * speed;
	y += sy * speed;
}

/*void Shape2d::move_normal(GLfloat speed, GLfloat fix[2], GLfloat r2) {
 if (speed != 0) {
 //sx = (sx - (2 * (sx * mx + sy * my) * mx)) * 0.9;
 //sy = (sy - (2 * (sx * mx + sy * my) * my)) * 0.9;
 //printf("x: %f, y: %f, now start: \n", x, y);
 GLfloat dist = sqrt(
 ((x - fix[0]) * (x - fix[0])) + ((y - fix[1]) * (y - fix[1])));
 GLfloat overlap = dist - s - r2;
 GLfloat normx = (x - fix[0]) / dist;
 GLfloat normy = (y - fix[1]) / dist;
 x -= overlap * normx;
 y -= overlap * normy;
 GLfloat dpn = sx * normx + sy * normy;
 printf("f[0]: %f, f[1]: %f, x: %f, y: %f, \ndist: %f, over: %f, normx: %f, normy: %f, dpn: %f \n",
 fix[0], fix[1], x, y, dist, overlap, normx, normy, dpn);
 //sx = tx * dpt;
 //sy = ty * dpt;
 sx = (sx - (2 * (dpn) * normx)) * 0.9;
 sy = (sy - (2 * (dpn) * normy)) * 0.9;
 printf("grey hit \n");
 }
 }*/

void Shape2d::move_normal(GLfloat speed, GLfloat fix[2], GLfloat r2) {
	if (speed != 0) {
		GLfloat dist = sqrt(
				((x - fix[0]) * (x - fix[0])) + ((y - fix[1]) * (y - fix[1])));
		GLfloat overlap = dist - s - r2;
		GLfloat normx = (x - fix[0]) / dist;
		GLfloat normy = (y - fix[1]) / dist;
		x -= overlap * normx;
		y -= overlap * normy;
		GLfloat fvx = -sx;
		GLfloat fvy = -sy;
		GLfloat kx = sx - fvx;
		GLfloat ky = sy - fvy;
		GLfloat m1 = 2.0 * (normx * kx + normy * ky) / (1 + 1);
		sx = (sx - m1 * 1 * normx) * 0.8;
		sy = (sy - m1 * 1 * normy) * 0.8;
	}
}

void Shape2d::move_normal_up(GLfloat speed, GLfloat fix[2], GLfloat r2,
		Shape2d *flipper) {
	if (speed != 0) {
		GLfloat dist = sqrt(
				((x - fix[0]) * (x - fix[0])) + ((y - fix[1]) * (y - fix[1])));
		GLfloat overlap = dist - s - r2;
		GLfloat normx = (x - fix[0]) / dist;
		GLfloat normy = (y - fix[1]) / dist;
		x -= overlap * normx;
		y -= overlap * normy;
		GLfloat theta = flipper->rotatelist[flipper->getCounter()][2];
		GLfloat fx1 = flipper->vertices[0][0];
		GLfloat fy1 = flipper->vertices[0][1];
		GLfloat fvx = cos(theta * flipper->getVelocityX()) * (fix[0] - fx1)
				- sin(theta * flipper->getVelocityX()) * (fix[1] - fy1);
		GLfloat fvy = sin(theta * flipper->getVelocityY()) * (fix[0] - fx1)
				+ cos(theta * flipper->getVelocityY()) * (fix[1] - fy1);
		fvx = (fvx - (fix[0] - fx1));
		fvy = (fvy - (fix[1] - fy1));
		GLfloat kx = fvx;
		GLfloat ky = fvy;
		GLfloat m1 = 2.0 * (normx * kx + normy * ky) / (1 + 1);
		sx = sx + (m1 * 1 * normx) * 0.5;
		sy = sy + (m1 * 1 * normy) * 0.5;
	}
}
void Shape2d::move_normal_down(GLfloat speed, GLfloat fix[2], GLfloat r2,
		Shape2d *flipper) {
	if (speed != 0) {
		GLfloat dist = sqrt(
				((x - fix[0]) * (x - fix[0])) + ((y - fix[1]) * (y - fix[1])));
		GLfloat overlap = dist - s - r2;
		GLfloat normx = (x - fix[0]) / dist;
		GLfloat normy = (y - fix[1]) / dist;
		x -= overlap * normx;
		y -= overlap * normy;
		GLfloat theta = flipper->rotatelist[flipper->getCounter()][2];
		GLfloat fx1 = flipper->vertices[0][0];
		GLfloat fy1 = flipper->vertices[0][1];
		GLfloat fvx = cos(theta * flipper->getVelocityX()) * (fix[0] - fx1)
				- sin(theta * flipper->getVelocityX()) * (fix[1] - fy1);
		GLfloat fvy = sin(theta * flipper->getVelocityY()) * (fix[0] - fx1)
				+ cos(theta * flipper->getVelocityY()) * (fix[1] - fy1);
		fvx = (fvx - (fix[0] - fx1));
		fvy = (fvy - (fix[1] - fy1));
		GLfloat kx = fvx;
		GLfloat ky = fvy;
		GLfloat m1 = 2.0 * (normx * kx + normy * ky) / (1 + 1);
		sx = sx + (m1 * 1 * normx) * 0.5;
		sy = sy + (m1 * 1 * normy) * 0.5;
	}
}

GLfloat Shape2d::getheight() {
	return y;
}

void Shape2d::setId(GLint i) {
	id = i;
}

GLint Shape2d::getId() {
	return id;
}

