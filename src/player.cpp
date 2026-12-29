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

void Player::update(){
    const Uint8* state = SDL_GetKeyboardState(NULL);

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
}

void Player::idleRender(SDL_Renderer* renderer, std::vector<SDL_Texture*> textures){
    //this is the row containing the commando idle frame, hard-coded, REMOVE LATER
    spriteData = spriteList[141];

    //build the source rectangle on the texture page (what chunk of it we take out) based on background info
    SDL_Rect srcRect;
    srcRect.x = spriteData.sourceX;
    srcRect.y = spriteData.sourceY;
    srcRect.w = spriteData.sourceWidth;
    srcRect.h = spriteData.sourceHeight;

    //player already has a rectangle with a defined location, so skip the location setting for now

    //render the tile from the matching texture page
    SDL_RenderCopyEx(renderer, (*(textures.begin() + spriteData.texturePageIndex)), &srcRect, &spriteRect, 0.0, nullptr, SDL_FLIP_NONE);
}