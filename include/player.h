#pragma once

#include"entity.h"
#include"tile.h"
#include<string>
#include<filesystem>
#include<fstream>
#include<vector>
#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

struct PlayerSprite{
    std::string spriteName;
    int frameIndex;
    int texturePageIndex;
    int sourceX;
    int sourceY;
    int sourceWidth;
    int sourceHeight;
    int targetX;
    int targetY;
    int originX;
    int originY;
};
class Player : public Entity{
    Tile* tilesTouching[4];
    float gravity = 3;
    int w = 10;
    int h = 10;
    SDL_Rect spriteRect{static_cast<int>(std::round(x)), static_cast<int>(std::round(y)), w, h}; //x, y, w, h is the order in which the sdl rect dimensions are created
    PlayerSprite spriteData;

    public:
    void move();
    void jump();
    bool aabbCheck(const Player& a, const Tile& b);
    void update();

    //temporary, to test rendering a single idle frame
    //TEMPORARY, REMOVE WHEN DONE
    void idleRender(SDL_Renderer* renderer, std::vector<SDL_Texture*> textures);
    std::vector<PlayerSprite> spriteList;
};