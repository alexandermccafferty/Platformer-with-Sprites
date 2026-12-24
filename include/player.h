#pragma once

#include"entity.h"
#include"tile.h"
#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

class Player : public Entity{
    Tile* tilesTouching[4];
    float gravity = 3;
    int w = 10;
    int h = 10;
    SDL_Rect spriteRect{static_cast<int>(std::round(x)), static_cast<int>(std::round(y)), w, h}; //x, y, w, h is the order in which the sdl rect dimensions are created
    public:
    void move();
    void jump();
    bool aabbCheck(const Player& a, const Tile& b);
    void update();
};