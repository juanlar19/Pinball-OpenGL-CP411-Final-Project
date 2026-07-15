/*
 * Description: 2d World hpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-28
 */

#ifndef SRC_2D_WORLD2D_HPP_
#define SRC_2D_WORLD2D_HPP_

#include <iostream>
#include <list>
#include <vector>
#include "shape2d.hpp"

class World2d {
private:
	std::list<Shape2d*> objlist;
public:
	World2d();
	~World2d();
	void draw();
	void reset();
	Shape2d *searchById(GLint i);
};

#endif /* SRC_2D_WORLD2D_HPP_ */
