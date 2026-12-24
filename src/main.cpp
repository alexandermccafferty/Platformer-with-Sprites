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

std::string getAssetPath(const std::string& relativePath) {
    char* basePath = SDL_GetBasePath();
    std::string path = std::string(basePath) + "assets/" + relativePath;
    std::replace(path.begin(), path.end(), '\\', '/');
    SDL_free(basePath);
    std::cout << path;
    return path;
}

//fill a std::map with info for each background
std::map<std::string, BackgroundData> initBackgrounds(){

    std::fstream bgFile;
    std::map<std::string, BackgroundData> bgMap;
    bgFile.open(getAssetPath("stageTable.csv").c_str());
    if(bgFile.is_open()){
        std::cout << "file open" << std::endl;
        //a string variable for each line
        std::string line;
        //skip the initial header line
        std::getline(bgFile, line);
        //go through each line
        while(std::getline(bgFile, line)){
            //create a stream with the strings you pull from the csv
            std::stringstream ss(line);
            //a data variable to put the seperated values in
            std::string bgName;
            std::string placeholder;
            int textureIndex, srcX, srcY, srcW, srcH, targetX, targetY, targetW, targetH;
            //read a line, splitting at , instead of \n
            //get background name
            std::getline(ss, placeholder, ',');
            bgName = placeholder;
            //get info for each rendering related variable
            std::getline(ss, placeholder, ',');
            textureIndex = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            srcX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            srcY = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            srcW = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            srcH = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            targetX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            targetY = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            targetW = std::stoi(placeholder);
            std::getline(ss, placeholder, '\n');
            targetH = std::stoi(placeholder);
            BackgroundData bgData{textureIndex, srcX, srcY, srcW, srcH, targetX, targetY, targetW, targetH};
            bgMap[bgName] = bgData;
        }
    }
    else{
        std::cout << "file not open" << std::endl;
    }
    return bgMap;
}

//same as background parse but for tiles, and putting into a vector instead of a map
std::vector<Tile> initTiles(){

    std::fstream bgFile;
    std::vector<Tile> tileList;
    bgFile.open(getAssetPath("tileTable.csv").c_str());
    if(bgFile.is_open()){
        std::cout << "file open" << std::endl;
        //a string variable for each line
        std::string line;
        //skip the initial header line
        std::getline(bgFile, line);
        //go through each line
        while(std::getline(bgFile, line)){
            std::stringstream ss(line);
            std::string placeholder;
            std::string roomName, tilesetName;
            int roomW, roomH, roomX, roomY, srcX, srcY, width, height, depth, scaleX, scaleY;

            std::getline(ss, placeholder, ',');
            roomName = placeholder;
            std::getline(ss, placeholder, ',');
            roomW = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            roomH = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            tilesetName = placeholder;
            std::getline(ss, placeholder, ',');
            roomX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            roomY = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            srcX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            srcY = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            width = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            height = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            depth = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            scaleX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            scaleY = std::stoi(placeholder);

            Tile tileData{roomName, roomW, roomH, tilesetName, roomX, roomY, srcX, srcY, width, height, depth, scaleX, scaleY};

            tileList.push_back(tileData);
        }
    }
    else{
        std::cout << "file not open" << std::endl;
    }
    return tileList;
}

int main(int argc, char* argv[]){
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;

    SDL_Init(SDL_INIT_EVERYTHING);
    IMG_Init(IMG_INIT_PNG);

    //testing for background and tile info
    std::map<std::string, BackgroundData> bgMap = initBackgrounds();
    std::cout << bgMap["bStorageTiles"].sourceX << std::endl;
    std::cout << bgMap["bStarsTransp"].targetWidth << std::endl;
    
    std::vector<Tile> tileList = initTiles();
    Tile tile = *(tileList.begin());
    std::cout << tile.depth << std::endl;
    std::cout << (*(tileList.begin())).height << std::endl;
    std::cout << tileList.begin()->roomX << std::endl;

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