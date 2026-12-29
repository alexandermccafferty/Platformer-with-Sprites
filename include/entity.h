#pragma once
struct Entity{
    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;
    virtual ~Entity();
    virtual void update();             
};