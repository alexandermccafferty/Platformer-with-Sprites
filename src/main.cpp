#include<iostream>
#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>
#include<filesystem>
#include<string>
#include<algorithm>

std::string getAssetPath(const std::string& relativePath) {
    char* basePath = SDL_GetBasePath();
    std::string path = std::string(basePath) + "assets/" + relativePath;
    std::replace(path.begin(), path.end(), '\\', '/');
    SDL_free(basePath);
    std::cout << path;
    return path;
}

int main(int argc, char* argv[]){
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;

    SDL_Init(SDL_INIT_EVERYTHING);

    window = SDL_CreateWindow("Risk of Sprinkle", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 750, 750, 0);
    renderer = SDL_CreateRenderer(window, -1, 0);
    texture = IMG_LoadTexture(renderer, getAssetPath("commando.png").c_str());

    SDL_Rect rectangle;
    rectangle.h = 750;
    rectangle.w = 750;
    rectangle.x = 0;
    rectangle.y = 0;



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
        SDL_RenderCopy(renderer, texture, NULL, &rectangle);
        SDL_RenderPresent(renderer);
    }

    return 0;
}