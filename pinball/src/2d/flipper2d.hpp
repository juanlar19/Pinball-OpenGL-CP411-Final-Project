/*
 * Description: 2d Flipper Object hpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-30
 */

#ifndef SRC_2D_FLIPPER2D_HPP_
#define SRC_2D_FLIPPER2D_HPP_

#include <GL/glut.h>
#include "wall2d.hpp"

class Flipper2d: public Wall2d {
private:
	bool check;
	bool clockwise;
	bool downacc;
	int counter;
	void rotate(GLfloat theta, int j);
public:
	Flipper2d(bool clock);
	void startrotation();
	void flip(GLfloat speed, bool raise);
	bool is_flipping();
	int getCounter();
};

#endif /* SRC_2D_FLIPPER2D_HPP_ */
