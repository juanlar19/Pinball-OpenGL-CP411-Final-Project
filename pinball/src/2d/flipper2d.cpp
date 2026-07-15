/*
 * Description: 2d Flipper Object cpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-30
 */

#include "flipper2d.hpp"

Flipper2d::Flipper2d(bool clock) {
	if (clock) {
		r = 1, g = 0, b = 0;
	} else {
		r = 0, g = 0, b = 1;
	}
	check = true;
	counter = 0;
	clockwise = clock;
	downacc = false;
}

void Flipper2d::rotate(GLfloat theta, int j) {
	if (j == 0) {
		rotatelist[j][0] = vertices[1][0];
		rotatelist[j][1] = vertices[1][1];
	} else {
		GLfloat newx = rotatelist[j - 1][0];
		GLfloat newy = rotatelist[j - 1][1];
		rotatePoints(vertices[0][0], vertices[0][1], &newx, &newy, theta);
		rotatelist[j][0] = newx;
		rotatelist[j][1] = newy;
	}
	rotatelist[j][2] = theta;
}

void Flipper2d::startrotation() {
	for (int i = 0; i <= 48; i++) {
		if (clockwise) {
			rotate(-i * 0.06 * M_PI / 180, i);
		} else {
			rotate(i * 0.06 * M_PI / 180, i);
		}
	}
}

void Flipper2d::flip(GLfloat speed, bool raise) {
	if (speed != 0) {
		if (counter < 0) {
			vertices[1][0] = rotatelist[0][0];
			vertices[1][1] = rotatelist[0][1];
			sx = 0;
			sy = 0;
			if (raise == true) {
				counter++;
			}
		} else if (counter > 48) {
			vertices[1][0] = rotatelist[48][0];
			vertices[1][1] = rotatelist[48][1];
			sx = 0;
			sy = 0;
			if (raise == false) {
				counter--;
			}
		} else if (counter <= 48 && counter >= 0) {
			if (raise) {
				vertices[1][0] = rotatelist[counter][0];
				vertices[1][1] = rotatelist[counter][1];
				sx = 1;
				sy = 1;
				counter++;
			} else {
				vertices[1][0] = rotatelist[counter][0];
				vertices[1][1] = rotatelist[counter][1];
				sx = 1;
				sy = 1;
				counter--;
			}
		}
	}
}

bool Flipper2d::is_flipping() {
	return (counter != 0);
}

int Flipper2d::getCounter() {
	return counter;
}

