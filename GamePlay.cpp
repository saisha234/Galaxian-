#include "GamePlay.h"
#include <cstring>

static Sound sound("sounds/explosion.wav");

void print_welcome(Surface &surface)
{
    
    Font font("fonts/FreeMonoBold.ttf", 50);
    Image image(font.render("Galaxian", RED));
    Rect rect = image.getRect();
    rect.x = W / 2 - rect.w / 2;
    rect.y = H / 4 - rect.h / 2;  // Positioning title at the top-center
    surface.put_image(image, rect);

    Font font1("fonts/FreeSerifBoldItalic.ttf", 30);
    Image image1(font1.render("Sahisa Mahat", WHITE));
    Rect rect1 = image1.getRect();
    rect1.x = W - rect1.w - 20;  // Positioned at the bottom right
    rect1.y = H - rect1.h - 20;
    surface.put_image(image1, rect1);

    Font font2("fonts/FreeMono.ttf", 30);
    Image image2(font2.render("Press P to play", WHITE));
    Rect rect2 = image2.getRect();
    rect2.x = W / 2 - rect2.w / 2; 
    rect2.y = rect.y + rect.h + 40;
    surface.put_image(image2, rect2);
}

void check_collison(Fleet * fleet, std::list< Laser > & laser_list, SpaceShip & spaceship, std::list< Explosion > & explosions, bool & reset)
{
    std::vector< Alien *> & alien_list = fleet->alien_vec();
    for (auto it = laser_list.begin(); it != laser_list.end();)
    {
        bool laser_collided = false;
        if (it->isalien())
        {
            if(does_collide((*it), spaceship) && !reset)
            {
                    spaceship.lives() -= 1;
                    reset = true;
                    laser_collided = true;
            } 
        }
        else
        {
                for (int i = 0; i < alien_list.size(); ++i)
                {
                    if ((alien_list[i])->isalive())
                    {
                        if (does_collide((*it), *(alien_list[i])))
                        {
                            alien_list[i]->health() -= 10;
                            if (alien_list[i]->health() <= 0)
                            {
                            alien_list[i]->isalive() = false;
                            spaceship.score() += alien_list[i]->score();
                            --fleet->no_of_aliens_alive();
                            explosions.push_back((*alien_list[i]));
                            sound.play();
                        }
                        laser_collided = true;
                        break;
                    }
                }   
            }
        }
        if (!laser_collided) ++it;
        else it = laser_list.erase(it);
    }
    for (int i = 0; i < alien_list.size(); ++i)
    {
        Alien * alien = alien_list[i];
        if (!alien->isalive()) continue;
        if (does_collide(*(alien), spaceship) && !reset)
        {
            alien->isalive() = false;
            spaceship.lives() -= 1;
            reset = true;
            break;
        }

    }
    return;
}

void print_new_wave(int wave, Surface & surface)
{
    Font font("fonts/FreeMonoBold.ttf", 20);
    char text[] = "Get Ready!!!";
    Image image(font.render("New wave incoming!!!", RED));
    Rect rect = image.getRect();
    rect.y = H/2 - rect.h;
    rect.x = W/2 - rect.w/2;
    surface.put_image(image, rect);
    Image image2(font.render(text, RED));
    rect = image2.getRect();
    rect.y = H/2 + 5;
    rect.x = W/2 - rect.w/2;
    surface.put_image(image2, rect);
    return;
}
void print_score(const SpaceShip & spaceship, Surface & surface)
{
    Font font("fonts/FreeSansBold.ttf", 20);
    char text[] = "SCORE: ";
    char rev_score_text[10];
    int score = spaceship.score();
    int len = 0;
    while (score != 0)
    {
        rev_score_text[len] = '0' + (score % 10);
        score /= 10;
        ++len;
    }
    rev_score_text[len] = '\0';
    char score_text[10];
    for (int i = len - 1; i >= 0; --i)
    {
        score_text[len - i - 1] = rev_score_text[i];
    }
    score_text[len] ='\0';
    if (len == 0)
    {
        score_text[0] = '0';
        score_text[1] = '\0';
    }
    Image image(font.render(text, RED));
    Rect rect = image.getRect();   
    surface.put_image(image, rect);
    Image image2(font.render(score_text, RED));
    Rect rect2 = image2.getRect();
    rect2.x += rect.w;
    surface.put_image(image2, rect2);
    return;
}

void draw_explosion(std::list< Explosion > & explosions, Surface & surface)
{
    int i = 0;
    for (auto it = explosions.begin(); it != explosions.end();)
    {
        if(it->state() == 15)
        {
            it = explosions.erase(it);
            continue;
        }
        else
        {
            const Rect & rect = it->get_rect();
            surface.put_circle(rect.x + rect.w/2, rect.y + rect.h/2, it->state() + 1, rand() % 255, rand() % 255, rand() % 255);
            ++(it->state());
        }
        ++it;
        ++i;
    }
    return;
}

void draw_lives(int lives, Image * img, Surface & surface)
{
    Rect rect = img->getRect();
    rect.x = W;
    for (int i = 0; i < lives; ++i)
    {
        rect.x -= (rect.w - 2);
        surface.put_image(*img,rect);
        rect.x -= 5;
    }
    return;
}

void draw_end_screen(Surface & surface)
{
    // Title "Galaxian" at the center of the screen
    Font font("fonts/FreeMono.ttf", 50);
    Image image(font.render("Game Over", RED));
    Rect rect = image.getRect();
    rect.x = W / 2 - rect.w / 2;
    rect.y = H / 4 - rect.h / 2;  // Positioning title at the top-center
    surface.put_image(image, rect);

    // Author name "Sahisa Mahat" at the bottom left corner
    Font font1("fonts/FreeMono.ttf", 30);
    Image image1(font1.render("Press Q to  quit", WHITE));
    Rect rect1 = image1.getRect();
    rect1.x = W - rect1.w - 20;  // Positioned at the bottom right
    rect1.y = H - rect1.h - 20;
    surface.put_image(image1, rect1);

    // Instructions "Press P to play" below the title
    Font font2("fonts/FreeMono.ttf", 30);
    Image image2(font2.render("Press P to play again", WHITE));
    Rect rect2 = image2.getRect();
    rect2.x = W / 2 - rect2.w / 2;  // Positioned in the center below the title
    rect2.y = rect.y + rect.h + 40;
    surface.put_image(image2, rect2);
}

int print_end(Surface & surface, Event & event)
{
    KeyPressed keypressed = get_keypressed();

    if (event.poll())
    {
        if (event.type() == QUIT || keypressed[SDLK_q])
        {
            std::cout << "event.type: " << event.type()
                      << " keypressed[p]: " << keypressed[SDLK_q] << std::endl;
            return 1;
        }
        else if (keypressed[SDLK_p])
        {
            keypressed[SDLK_p] = false;
            return -1;
        }
    }
    surface.lock();
    surface.fill(BLACK);
    draw_end_screen(surface);
    surface.unlock();
    surface.flip();
    
    return 0;
}
