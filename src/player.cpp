//CMake include_directories lets us seek includes outside the current folder
#include"player.h"

void Player::move(){
    const Uint8* state = SDL_GetKeyboardState(NULL);

    //the keyboard state array is indexed using SDL_SCANCODE_(desired key)
    //scancodes are based on the physical location on a qwerty layout, so other layouts, even if labeled differently, will return scancode w if they press the 2nd letter button
    if(state[SDL_SCANCODE_A] || state[SDL_SCANCODE_LEFT]){
        x -= vx;
        spriteRect.x -= vx;
    }
    if(state[SDL_SCANCODE_D] || state[SDL_SCANCODE_RIGHT]){
        x -= vx;
        spriteRect.x -= vx;
    }
}

void Player::jump(){
    //if on ground, apply upward velocity
}

void Player::update(SDL_Renderer* renderer, const std::vector<SDL_Texture*>& textureList){
    const Uint8* state = SDL_GetKeyboardState(NULL);

    SDL_RendererFlip flip = SDL_FLIP_NONE;
    //check collisions in update, add into array, pass array to move and jump for them to check?

    //call for move

    //check if jump inputted
    if(state[SDL_SCANCODE_SPACE] || state[SDL_SCANCODE_UP]){
        jump();
    }

    //apply gravity, check for floor
    //if not colliding
    vy += gravity;
    y += vy;
    //check for floor, reset position and vy

    drawPlayer(renderer, idleAnim, textureList, flip);
}

//for single frame animations
void Player::drawPlayer(SDL_Renderer* renderer, PlayerSpriteData spriteData, const std::vector<SDL_Texture*>& textureList, SDL_RendererFlip flip){
    
    //take a chunk of the spritesheet based on spriteData numbers
    SDL_Rect srcRect;
    srcRect.x = spriteData.sourceX;
    srcRect.y = spriteData.sourceY;
    srcRect.w = spriteData.sourceWidth;
    srcRect.h = spriteData.sourceHeight;

    //player already has a rectangle with a defined location, so skip the location setting for now
    //TEMPORARY: *10 to magnify for visual testing clarity
    spriteRect.h = spriteData.sourceHeight*10;
    spriteRect.w = spriteData.sourceWidth*10;

    SDL_RenderCopyEx(renderer, textureList[spriteData.texturePageIndex], &srcRect, &spriteRect, 0.0, nullptr, flip);
}

//overloaded for multiple frame animations (takes vector instead)
void Player::drawPlayer(SDL_Renderer* renderer, const std::vector<PlayerSpriteData>& spriteData, const std::vector<SDL_Texture*>& textureList, SDL_RendererFlip flip){
    //TO DO: figure out how to draw over time
}

//go through the sprite list and grab sprite data for each animation
void Player::loadAnims(std::vector<PlayerSpriteData> allSpriteList){
    idleAnim = allSpriteList[SpriteID::sGManIdle];
    jumpAnim = allSpriteList[SpriteID::sGManJump];
    for(int i = SpriteID::sGManWalk; i <= SpriteID::sGManWalk_End; i++){
        walkAnim.push_back(allSpriteList[i]);
    }
}