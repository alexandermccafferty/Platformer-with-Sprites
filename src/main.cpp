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

    //important main loop incrementers and states
    bool running = true;
    SDL_Event event;
    const float FIXED_DT = 1.0f / 60.0f; //60Hz deterministic physics step
    float accumulator = 0.0f;
    Uint64 lastTime = SDL_GetPerformanceCounter();
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());

    //MAIN LOOP
    while(running){
        Uint64 now = SDL_GetPerformanceCounter();
        float frameTime = static_cast<float>((now - lastTime) / freq);
        lastTime = now;

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
                return false;
            }
        }

        // Clamp frameTime to prevent a "spiral of death" if the window is dragged or paused
        if (frameTime > 0.25f) {
            frameTime = 0.25f;
        }

        accumulator += frameTime;

        //poll inputs every frame so controls feel immediate
        //might just handle inputs in the player update function, might pass it in from here, not decided yet

        // 3. Step physics in exact 1/60s slices until caught up
        while (accumulator >= FIXED_DT) {
            //updatePhysics
            accumulator -= FIXED_DT;
        }

        // render every frame, not in the dt loop. physics need to be consisntent, visuals can be as smooth as you wish
        //renderAll
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        //SDL_RenderCopy(renderer, texture, NULL, &rectangle);
        commandoExample.update(renderer, textureList, FIXED_DT);
        renderStage(tileList, RoomTileID::r1_1_1, RoomTileID::r1_1_1_End, bgMap, textureList, renderer);
        SDL_RenderPresent(renderer);
    }
    return 0;
}