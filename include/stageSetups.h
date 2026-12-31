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
#include<tileIDs.h>

std::string getAssetPath(const std::string& relativePath);
std::string getPrivatePath(const std::string& relativePath);
std::map<std::string, BackgroundData> initBackgrounds();
std::vector<Tile> initTiles();
std::vector<SDL_Texture*> initTextures(SDL_Renderer* renderer);
void tileRender(const std::map<std::string, BackgroundData>& bgMap, const std::vector<SDL_Texture*>& textures, SDL_Renderer* renderer, Tile tile);
std::vector<PlayerSpriteData> initSprites();
void renderStage(std::vector<Tile>& tileList, int startID, int endID, const std::map<std::string, BackgroundData>& bgMap, const std::vector<SDL_Texture*>& textureList, SDL_Renderer* renderer);