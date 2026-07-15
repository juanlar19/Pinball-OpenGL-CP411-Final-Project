/*
 * Description: 2d Wolrd cpp file
 * Author: Juan Larrota Bernal
 * Version: 2024-11-28
 */

#include <windows.h>
#include <mmsystem.h>
#include "world2d.hpp"
#include "circle.hpp"
#include "wall2d.hpp"
#include "flipper2d.hpp"

#include <stdio.h>

extern GLfloat speed;
extern bool flipped1;
extern bool flipped2;
extern bool paused;
extern bool lost;
extern int score;

using namespace std;

World2d::World2d() {
	Shape2d *obj = NULL;
	Wall2d *wall = NULL;
	GLfloat temp[10][2];
	wall = new Wall2d();

	temp[0][0] = -225, temp[0][1] = -375;
	temp[1][0] = 225, temp[1][1] = -375;
	temp[2][0] = 225, temp[2][1] = -350;
	temp[3][0] = -225, temp[3][1] = -350;
	wall->addvertices(4, temp);
	obj = wall;
	obj->setId(4);
	objlist.push_back(obj);

	temp[0][0] = -225, temp[0][1] = -375;
	temp[1][0] = -200, temp[1][1] = -375;
	temp[2][0] = -200, temp[2][1] = 400;
	temp[3][0] = -225, temp[3][1] = 400;
	wall = new Wall2d();
	wall->addvertices(4, temp);
	obj = wall;
	obj->setId(4);
	objlist.push_back(obj);

	temp[0][0] = 225, temp[0][1] = -375;
	temp[1][0] = 225, temp[1][1] = 400;
	temp[2][0] = 200, temp[2][1] = 400;
	temp[3][0] = 200, temp[3][1] = -375;
	wall = new Wall2d();
	wall->addvertices(4, temp);
	obj = wall;
	obj->setId(4);
	objlist.push_back(obj);

	temp[0][0] = -225, temp[0][1] = 400;
	temp[1][0] = -225, temp[1][1] = 375;
	temp[2][0] = 225, temp[2][1] = 375;
	temp[3][0] = 225, temp[3][1] = 400;
	wall = new Wall2d();
	wall->addvertices(4, temp);
	obj = wall;
	obj->setId(4);
	objlist.push_back(obj);

	temp[0][0] = 200, temp[0][1] = 320;
	temp[1][0] = 145, temp[1][1] = 300;
	wall = new Wall2d();
	wall->addvertices(2, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = 130, temp[0][1] = -170;
	temp[1][0] = 80, temp[1][1] = -210;
	wall = new Wall2d();
	wall->addvertices(2, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = -130, temp[0][1] = -170;
	temp[1][0] = -80, temp[1][1] = -210;
	wall = new Wall2d();
	wall->addvertices(2, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = -150, temp[0][1] = -50;
	temp[1][0] = -130, temp[1][1] = -170;
	wall = new Wall2d();
	wall->addvertices(2, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = 150, temp[0][1] = -50;
	temp[1][0] = 130, temp[1][1] = -170;
	wall = new Wall2d();
	wall->addvertices(2, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = -200, temp[0][1] = 250;
	temp[1][0] = -160, temp[1][1] = 300;
	temp[2][0] = -200, temp[2][1] = 375;
	wall = new Wall2d();
	wall->addvertices(3, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = -160, temp[0][1] = 300;
	temp[1][0] = -30, temp[1][1] = 375;
	temp[2][0] = -200, temp[2][1] = 375;
	wall = new Wall2d();
	wall->addvertices(3, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = -200, temp[0][1] = 150;
	temp[1][0] = -140, temp[1][1] = 120;
	wall = new Wall2d();
	wall->addvertices(2, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = 200, temp[0][1] = 150;
	temp[1][0] = 140, temp[1][1] = 120;
	wall = new Wall2d();
	wall->addvertices(2, temp);
	obj = wall;
	obj->setId(5);
	objlist.push_back(obj);

	temp[0][0] = -50, temp[0][1] = 100;
	wall = new Wall2d();
	wall->changeColor(0.5, 0.5, 1);
	wall->addvertices(1, temp);
	wall->setScale(18);
	obj = wall;
	obj->setId(100);
	objlist.push_back(obj);

	temp[0][0] = 50, temp[0][1] = 100;
	wall = new Wall2d();
	wall->changeColor(0.5, 0.5, 1);
	wall->addvertices(1, temp);
	wall->setScale(18);
	obj = wall;
	obj->setId(100);
	objlist.push_back(obj);

	temp[0][0] = 160, temp[0][1] = 80;
	wall = new Wall2d();
	wall->changeColor(1, 0.5, 0.5);
	wall->addvertices(1, temp);
	wall->setScale(8);
	obj = wall;
	obj->setId(500);
	objlist.push_back(obj);

	temp[0][0] = -160, temp[0][1] = 80;
	wall = new Wall2d();
	wall->changeColor(1, 0.5, 0.5);
	wall->addvertices(1, temp);
	wall->setScale(8);
	obj = wall;
	obj->setId(500);
	objlist.push_back(obj);

	temp[0][0] = 60, temp[0][1] = 220;
	wall = new Wall2d();
	wall->changeColor(0.5, 1, 0.5);
	wall->addvertices(1, temp);
	wall->setScale(24);
	obj = wall;
	obj->setId(50);
	objlist.push_back(obj);

	temp[0][0] = -60, temp[0][1] = 220;
	wall = new Wall2d();
	wall->changeColor(0.5, 1, 0.5);
	wall->addvertices(1, temp);
	wall->setScale(24);
	obj = wall;
	obj->setId(50);
	objlist.push_back(obj);

	temp[0][0] = 0, temp[0][1] = 25;
	wall = new Wall2d();
	wall->changeColor(0.5, 1, 0.5);
	wall->addvertices(1, temp);
	wall->setScale(24);
	obj = wall;
	obj->setId(50);
	objlist.push_back(obj);

	temp[0][0] = -80, temp[0][1] = -210;
	temp[1][0] = -30, temp[1][1] = -245;
	wall = new Flipper2d(false);
	wall->addvertices(2, temp);
	wall->startrotation();
	obj = wall;
	obj->setId(2);
	objlist.push_back(obj);

	temp[0][0] = 80, temp[0][1] = -210;
	temp[1][0] = 30, temp[1][1] = -245;
	wall = new Flipper2d(true);
	wall->addvertices(2, temp);
	wall->startrotation();
	obj = wall;
	obj->setId(3);
	objlist.push_back(obj);

	obj = new Circle(8);
	obj->translate(175, 350);
	obj->setId(1);
	objlist.push_back(obj);
}

World2d::~World2d() {
	Shape2d *obj;
	while (!objlist.empty()) {
		obj = objlist.front();
		objlist.pop_front();
		free(obj);
	}
}

void World2d::draw() {
	std::list<Shape2d*>::iterator it;
	for (it = objlist.begin(); it != objlist.end(); ++it) {
		if ((*it)->getId() == 1) {
			if ((*it)->getheight() > -325) {
				std::list<Shape2d*>::iterator it2;
				GLfloat fix[2] = { 0, 0 };
				bool test = false;
				for (it2 = objlist.begin(); it2 != objlist.end(); ++it2) {
					if ((*it2)->getId() != 1) {
						test = (*it)->is_touching((*it2)->nvertices,
								(*it2)->vertices, fix, (*it2)->getScale());
						if (test) {
							/*PlaySound((LPCSTR) "hit.wav", NULL,
							 SND_FILENAME | SND_ASYNC);*/
							if ((*it2)->getId() == 2
									&& (*it2)->getVelocityX() != 0) {
								(*it)->move_normal_up(speed, fix,
										(*it2)->getScale(), (*it2));
							} else if ((*it2)->getId() == 3
									&& (*it2)->getVelocityX() != 0) {
								(*it)->move_normal_down(speed, fix,
										(*it2)->getScale(), (*it2));
							} else {
								if ((*it2)->getId() == 50) {
									score += 50;
									PlaySound((LPCSTR) "greenpoint.wav", NULL,
									SND_FILENAME | SND_ASYNC);
								} else if ((*it2)->getId() == 100) {
									score += 100;
									PlaySound((LPCSTR) "bluepoint.wav", NULL,
									SND_FILENAME | SND_ASYNC);
								} else if ((*it2)->getId() == 500) {
									score += 500;
									PlaySound((LPCSTR) "redpoint.wav", NULL,
									SND_FILENAME | SND_ASYNC);
								}
								(*it)->move_normal(speed, fix,
										(*it2)->getScale());
							}
						}
					}
				}
				(*it)->move(speed);
			} else {
				glutIdleFunc(NULL);
				paused = true;
				lost = true;
				PlaySound((LPCSTR) "lose.wav", NULL,
				SND_FILENAME | SND_ASYNC);
			}
		}
		if ((*it)->getId() == 2) {
			(*it)->flip(speed, flipped1);
		}
		if ((*it)->getId() == 3) {
			(*it)->flip(speed, flipped2);
		}
		(*it)->draw();
	}
}

void World2d::reset() {
	Shape2d *obj = NULL;
	obj = this->searchById(1);
	obj->reset();
	obj->reset_ball();
	obj->setScale(8);
	obj->translate(175, 350);
}

Shape2d* World2d::searchById(GLint i) {
	std::list<Shape2d*>::iterator it;
	for (it = objlist.begin(); it != objlist.end(); ++it) {
		if ((*it)->getId() == i)
			return *it;
	}
	return NULL;
}

