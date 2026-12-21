#include<iostream>
#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>
#include<filesystem>
#include<fstream>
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

void renderTile(){
    struct BackgroundData{
        int TexturePageIndex;
        int SourceX;
        int SourceY;
        int SourceWidth;
        int SourceHeight;
        int TargetX;
        int TargetY;
        int TargetWidth;
        int TargetHeight;
    };

    std::fstream bgFile;
    bgFile.open(getAssetPath("stageTable.csv").c_str());
    if(bgFile.is_open()){
        //a string variable for each line
        std::string line;
        //go through each line
        while(std::getline(bgFile, line)){
            //create a stream with the strings you pull from the csv
            std::stringstream ss(line);
            //a data variable to put the seperated values in
            std::string data;
            //read each line, splitting at , instead of \n
            std::getline(ss, data, ',');
            std::cout << data << " ";
        }
        
    }
    bgFile.close();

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
    renderTile();
    return 0;
}