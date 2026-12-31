#include<stageSetups.h>


std::string getAssetPath(const std::string& relativePath) {
    //get base path that this is running from
    char* basePath = SDL_GetBasePath();
    //add assets, and from assets, add file name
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
        using namespace RoomTileID;
        std::sort(tileList.begin() + r1_1_1, tileList.begin() + r1_1_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r1_1_2, tileList.begin() + r1_1_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r1_1_3, tileList.begin() + r1_1_3_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r1_2_1, tileList.begin() + r1_2_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r1_2_2, tileList.begin() + r1_2_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r1_2_3, tileList.begin() + r1_2_3_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r2_1_1, tileList.begin() + r2_1_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r2_1_2, tileList.begin() + r2_1_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r2_2_1, tileList.begin() + r2_2_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r2_2_2, tileList.begin() + r2_2_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r2Cutscene3, tileList.begin() + r2Cutscene3_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r3_1_1, tileList.begin() + r3_1_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r3_1_2, tileList.begin() + r3_1_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r3_2_1, tileList.begin() + r3_2_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r3_2_2, tileList.begin() + r3_2_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r4_1_1, tileList.begin() + r4_1_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r4_1_2, tileList.begin() + r4_1_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r4_2_1, tileList.begin() + r4_2_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r4_2_2, tileList.begin() + r4_2_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r5_1_1, tileList.begin() + r5_1_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r5_1_2, tileList.begin() + r5_1_2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + r6_1_1, tileList.begin() + r6_1_1_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + rCutscene2, tileList.begin() + rCutscene2_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + rCutscene4, tileList.begin() + rCutscene4_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + rHost, tileList.begin() + rHost_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + rPigbeach, tileList.begin() + rPigbeach_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
        std::sort(tileList.begin() + rStorage, tileList.begin() + rStorage_End + 1, [](const Tile &a, const Tile &b){ 
            return a.depth > b.depth; 
        });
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
void tileRender(const std::map<std::string, BackgroundData>& bgMap, const std::vector<SDL_Texture*>& textures, SDL_Renderer* renderer, Tile tile){
    //get background info corresponding to the current tile's tileset
    const BackgroundData& bg = bgMap.at(tile.tilesetName);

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

std::vector<PlayerSpriteData> initSprites(){
    std::fstream bgFile;
    std::vector<PlayerSpriteData> spriteList;
    bgFile.open(getAssetPath("spriteTable.csv").c_str());
    if(bgFile.is_open()){
        //a string variable for each line
        std::string line;
        //skip the initial header line
        std::getline(bgFile, line);
        //go through each line
        while(std::getline(bgFile, line)){
            std::stringstream ss(line);
            std::string placeholder;
            int frameIndex, textureIndex, sourceX, sourceY, sourceWidth, sourceHeight, targetX, targetY, originX, originY;

            //skip first row (sprite name not needed for rendering)
            std::getline(ss, placeholder, ',');

            std::getline(ss, placeholder, ',');
            frameIndex = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            textureIndex = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            sourceX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            sourceY = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            sourceWidth = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            sourceHeight = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            targetX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            targetY = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            originX = std::stoi(placeholder);
            std::getline(ss, placeholder, ',');
            originY = std::stoi(placeholder);

            PlayerSpriteData spriteInfo{frameIndex, textureIndex, sourceX, sourceY, sourceWidth, sourceHeight, targetX, targetY, originX, originY};

            spriteList.push_back(spriteInfo);
        }
    }
    else{
        std::cout << "file not open: " << getAssetPath("spriteTable.csv") << std::endl;
    }
    return spriteList;
}

//pass in IDs from the tileIDs header
void renderStage(std::vector<Tile>& tileList, int startID, int endID, const std::map<std::string, BackgroundData>& bgMap, const std::vector<SDL_Texture*>& textureList, SDL_Renderer* renderer){
    //sort tiles by depth, largest to smallest
    //items with bigger depth are farther back, SDL renders the latter texture on top of the overlapping former

    //go from startID to end ID and use tileRender on each
    for(int i = startID; i <= endID; i++){
        tileRender(bgMap, textureList, renderer, tileList[i]);
    }
}