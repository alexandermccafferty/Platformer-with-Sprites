#pragma once

#include"entity.h"
#include"tile.h"
#include<string>
#include<filesystem>
#include<fstream>
#include<vector>
#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>
#include"spriteIDs.h"

struct PlayerSpriteData{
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
    int x = 10;
    int y = 10;
    int w = 20;
    int h = 20;
    SDL_Rect spriteRect{static_cast<int>(std::round(x)), static_cast<int>(std::round(y)), w, h}; //x, y, w, h is the order in which the sdl rect dimensions are created
    SDL_Rect collisionRect;

    //player animation data
    PlayerSpriteData idleAnim;
    PlayerSpriteData jumpAnim;
    std::vector<PlayerSpriteData> walkAnim;

    //NOT USING THESE FOR THE PLATFORMER
    /*std::vector<PlayerSpriteData> primaryAnim;
    std::vector<PlayerSpriteData> secondaryAnim;
    std::vector<PlayerSpriteData> utilityAnim;
    std::vector<PlayerSpriteData> specialAnim;*/

    void drawPlayer(SDL_Renderer* renderer, PlayerSpriteData spriteData, const std::vector<SDL_Texture*>& texureList, SDL_RendererFlip flip);
    void drawPlayer(SDL_Renderer* renderer, const std::vector<PlayerSpriteData>& spriteData,const std::vector<SDL_Texture*>& texureList, SDL_RendererFlip flip);

    void move();
    void jump();
    bool aabbCheck(const Player& a, const Tile& b);

    public:
    //called every frame for position adjustment, actions taken, drawing, and collisions
    void update(SDL_Renderer* renderer, const std::vector<SDL_Texture*>& textureList);
    //get SpriteData for each animation
    void loadAnims(std::vector<PlayerSpriteData> allSpriteList);
};