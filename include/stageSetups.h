#pragma once

#include<iostream>
#include<filesystem>
#include<fstream>
#include<algorithm>
#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>
#include<map>
#include<tile.h>
#include<vector>
#include<player.h>

std::string getAssetPath(const std::string& relativePath);
std::string getPrivatePath(const std::string& relativePath);
std::map<std::string, BackgroundData> initBackgrounds();
std::vector<Tile> initTiles();
std::vector<SDL_Texture*> initTextures(SDL_Renderer* renderer);
void tileRender(std::map<std::string, BackgroundData> bgMap, std::vector<SDL_Texture*> textures, SDL_Renderer* renderer, Tile tile);
std::vector<PlayerSpriteData> initSprites();