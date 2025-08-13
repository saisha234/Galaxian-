#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include "Fleet.h"
#include <list>
#include "SpaceShip.h"
#include "Explosions.h"
#include "Laser.h"
#include "Sound.h"

void print_welcome(Surface & surface);
void check_collison(Fleet *, std::list< Laser > &, SpaceShip &, std::list< Explosion > &, bool &);
void print_new_wave(int level, Surface & surface);
void print_score(const SpaceShip &, Surface &);
void draw_explosion(std::list< Explosion > & explosions, Surface & surface);
void draw_lives(int lives, Image * img, Surface & surface);
// print exit message or end game or game over
void draw_end_screen(Surface & surface);
int print_end(Surface & surface, Event & event);

#endif



