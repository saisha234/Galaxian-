// File: main.cpp
// Name: Sahisa Mahat
#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <cmath>
#include <cstdlib>
#include <sstream>

#include "Includes.h"
#include "Constants.h"
#include "compgeom.h"
#include "Surface.h"
#include "Event.h"
#include "Star.h"
#include "SpaceShip.h"
#include "Fleet.h"
#include "GamePlay.h"
#include "Explosions.h"

bool game_over = false;

int game_execute(Surface & surface, Event & event)
{
    Image * spaceship_img = new Image("images/galaxian/GalaxianGalaxip.gif");
    Star stars[N_stars];
    int RATE = 500/60;
    int wave = 1;
    SpaceShip spaceship;
    Alien::set_spaceship(&spaceship);
    std::list< Laser > laser_list;
    Fleet * fleet = new Fleet(wave);
    int next_fleet_delay = 500;
    int last_fleet_elapsed_time = 0;
    std::list< Explosion > explosions;
    bool spaceship_reset = false;
    int reset_time = 0;
    int reset_i = 1;
    bool welcome_state = true;
    // bool gameplay = false
    while (welcome_state)
    {
        
        int start = getTicks();
        KeyPressed keypressed = get_keypressed();
        if (keypressed[SDLK_p])
        {welcome_state = false;break;}
        if (event.poll() && event.type() == QUIT) break;
        surface.lock();
        surface.fill(BLACK);
        print_welcome(surface);
        print_stars(stars, surface);
        surface.unlock();
        surface.flip();
        make_stars_fall(stars);
        int end = getTicks();
        int dt = RATE - (end - start);
        if (dt > 0) delay(dt); 
    }
    while (!welcome_state)
    {
        int start = getTicks();
        KeyPressed keypressed = get_keypressed();
        if (event.poll() && event.type() == QUIT) return 1;
        
        if (spaceship.lives() == 0)
            break;
            // return spaceship.score();
        
        if (keypressed[LEFTARROW]) spaceship.move_left();
        else if (keypressed[RIGHTARROW]) spaceship.move_right();
        if (keypressed[SPACE] && fleet->no_of_aliens_alive() != 0 && !spaceship_reset)
            spaceship.shoot(laser_list);
        surface.lock();
        surface.fill(BLACK);
        print_stars(stars, surface);
        print_lasers(laser_list, surface);
        if (!spaceship_reset) spaceship.print(surface);
        else
        {
            ++reset_time;
            if (reset_time > 150)
            {
                spaceship_reset = false;
                reset_time = 0;
                reset_i = 0;
            }
            if (reset_time <= (reset_i * 10))
            {
                spaceship.print(surface);
            }
            else
            {
                if (reset_time % 10 == 0) reset_i += 2;
            }
        }
        
        draw_lives(spaceship.lives(), spaceship_img, surface);
        draw_explosion(explosions, surface);
        fleet->print(surface);
        print_score(spaceship, surface);
        if (fleet->no_of_aliens_alive() == 0 && laser_list.size() == 0)
        {
            ++last_fleet_elapsed_time;
            if (last_fleet_elapsed_time >= next_fleet_delay)
            {
                ++wave;
                if (wave > 4) fleet = new Fleet(4);
                else fleet = new Fleet(wave);
                last_fleet_elapsed_time = 0;
            }
            else
            {
                print_new_wave(wave, surface);
            }
        }
        surface.unlock();
        surface.flip();
        make_stars_fall(stars);
        move_lasers(laser_list);
        fleet->move(laser_list);
        check_collison(fleet, laser_list, spaceship, explosions, spaceship_reset);
        spaceship.increase_last_bullet_fired_time();
       
        int end = getTicks();
        int dt = RATE - (end - start);
        if (dt > 0) delay(dt); 
    }
    return 0;
}
void  game_loop()
{
    Surface surface(W, H);
    Event event;
    int game_state = 0;
    bool user_choice = false;
    int score;
     Music music("sounds/GameLoop.ogg");
     music.play();
    while (1)
    {
        if (game_state == 0)
        {
            game_state = game_execute(surface, event);
            
            ++game_state;
            std::cout << game_state << std::endl;
        }
        if (game_state == 1)
        {
            int input = print_end(surface, event);
            // if it presses p then it returns -1
            // then it starts again
            if (input == -1)
            {
                game_state = 0;
            }
            //if it presses q then it returns 1
            // and it ends the game
            else if (input == 1)
                ++game_state;
            else game_state = 1;
            // it just keeps waiting for input
        }
        if (game_state == 2) return;
    }
}
int main(int argc, char* argv[])
{
    game_loop();
    
    return 0;
}
