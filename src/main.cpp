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
    //get base path that this is running from
    char* basePath = SDL_GetBasePath();
    //add asses, and from assets, add file name
    std::string path = std::string(basePath) + "assets/" + relativePath;
    //get rid of backslashes if we're on windows and replace them with forward slashes
    std::replace(path.begin(), path.end(), '\\', '/');
    //free the SDL path memory
    SDL_free(basePath);
    //return as std::string
    return path;
}

//for getting ROR1 spritesheets, native to my pc, which will not be included in GitHub
//must add privAssets to CMake copy list for this to work.
std::string getPrivatePath(const std::string& relativePath) {
    char* basePath = SDL_GetBasePath();
    std::string path = std::string(basePath) + "privAssets/" + relativePath;
    std::replace(path.begin(), path.end(), '\\', '/');
    SDL_free(basePath);
    return path;
}

//fill a std::map with info for each background
std::map<std::string, BackgroundData> initBackgrounds(){

    std::fstream bgFile;
    std::map<std::string, BackgroundData> bgMap;
    bgFile.open(getAssetPath("stageTable.csv").c_str());
    if(bgFile.is_open()){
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

//put each spritesheet into a texture, pointers to those textures go into a vector for access
//uses for loop iteration 1-22 since there are 22 spritesheets, and that isn't going to change
std::vector<SDL_Texture*> initTextures(SDL_Renderer* renderer){
    std::vector<SDL_Texture*> textureList;
    int spriteSheetAmount = 22;
    for(int i = 1; i <= spriteSheetAmount; i++){
        SDL_Texture* currentTexture = IMG_LoadTexture(renderer, (getPrivatePath(std::to_string(i)) + ".png").c_str());
        textureList.push_back(currentTexture);
    }

    return textureList;
}

//I asked AI on the math for rendering. Since Risk Of Rain was made with GameMaker, and I don't know how that rendering works, AI broke it down for me.
//bg sourceX & Y tell you where that tileset starts on the texture.
//tile sourceX & Y tell you the specific tile's origin location on that tileset
//targetX & Y variables are offsets related to empty pixels. if the spritesheet had any transparent padding space, this will cut it out
//all of the background and tile information was derived using UndertaleModTool from my copy of Risk of Rain on Steam.
void tileRender(std::map<std::string, BackgroundData> bgMap, std::vector<SDL_Texture*> textures, SDL_Renderer* renderer, Tile tile){
    //get background info corresponding to the current tile's tileset
    const BackgroundData& bg = bgMap[tile.tilesetName];

    //build the source rectangle on the texture page (what chunk of it we take out) based on background info
    SDL_Rect srcRect;
    srcRect.x = bg.sourceX + (tile.sourceX - bg.targetX);
    srcRect.y = bg.sourceY + (tile.sourceY - bg.targetY);
    srcRect.w = tile.width;
    srcRect.h = tile.height;

    //apply position components to the tile object's spriteTile member, of type SDL_Rect
    tile.spriteTile.x = tile.roomX;
    tile.spriteTile.y = tile.roomY;
    tile.spriteTile.w = static_cast<int>(tile.width * std::abs(tile.scaleX));
    tile.spriteTile.h = static_cast<int>(tile.height * std::abs(tile.scaleY));

    //handle mirrored tiles (if ScaleX or ScaleY is negative)
    SDL_RendererFlip flip = SDL_FLIP_NONE;
    if (tile.scaleX < 0) flip = static_cast<SDL_RendererFlip>(flip | SDL_FLIP_HORIZONTAL);
    if (tile.scaleY < 0) flip = static_cast<SDL_RendererFlip>(flip | SDL_FLIP_VERTICAL);

    //render the tile from the matching texture page
    SDL_RenderCopyEx(renderer, (*(textures.begin() + bg.texturePageIndex)), &srcRect, &tile.spriteTile, 0.0, nullptr, flip);
}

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
        tileRender(bgMap, textureList, renderer, tileList[0]);
        tileRender(bgMap, textureList, renderer, tileList[1]);
        tileRender(bgMap, textureList, renderer, tileList[2]);
        SDL_RenderPresent(renderer);
    }
    return 0;
}