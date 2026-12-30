#include<iostream>
#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>
#include<filesystem>
#include<fstream>
#include<string>
#include<algorithm>
#include<map>
#include<vector>
#include<tile.h>
#include<stageSetups.h>
#include<player.h>

int main(int argc, char* argv[]){
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;

    SDL_Init(SDL_INIT_EVERYTHING);
    IMG_Init(IMG_INIT_PNG);

    //testing for background and tile info
    std::map<std::string, BackgroundData> bgMap = initBackgrounds();
    
    std::vector<Tile> tileList = initTiles();

    window = SDL_CreateWindow("Risk of Sprinkle", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 750, 750, 0);
    renderer = SDL_CreateRenderer(window, -1, 0);
    texture = IMG_LoadTexture(renderer, getPrivatePath("1.png").c_str());

    std::vector<SDL_Texture*> textureList = initTextures(renderer);
    //texture = IMG_LoadTexture(renderer, getAssetPath("commando.png").c_str());
    tileRender(bgMap, textureList, renderer, *(tileList.begin() + 1));
    texture = textureList[1];

    SDL_Rect rectangle;
    rectangle.h = 750;
    rectangle.w = 750;
    rectangle.x = 0;
    rectangle.y = 0;

    std::vector<PlayerSpriteData> spriteList = initSprites();

    Player commandoExample;
    commandoExample.loadAnims(spriteList);

    bool running = true;
    SDL_Event event;
    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
                return false;
            }
        }
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        //SDL_RenderCopy(renderer, texture, NULL, &rectangle);
        //tile render testing
        for(int i = 0; i < 10000; i++){
            tileRender(bgMap, textureList, renderer, tileList[i]);
        }
        commandoExample.update(renderer, textureList);
        SDL_RenderPresent(renderer);
    }
    return 0;
}