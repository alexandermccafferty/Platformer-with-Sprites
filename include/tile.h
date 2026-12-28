#pragma once

#include<string>
#include<SDL2/SDL.h>

//info for tiles and backgrounds for stage building
struct Tile{
std::string roomName;
int roomWidth;
int roomHeight;
std::string tilesetName;
int roomX;
int roomY;
int sourceX;
int sourceY;
int width;
int height;
int depth;
int scaleX;
int scaleY;
SDL_Rect collisionTile;
SDL_Rect spriteTile;
};

//this will hold information necessary to constructing tiles
struct BackgroundData{
    int texturePageIndex;
    int sourceX;
    int sourceY;
    int sourceWidth;
    int sourceHeight;
    int targetX;
    int targetY;
    int targetWidth;
    int targetHeight;
};
