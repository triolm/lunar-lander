#pragma once
#include "Entity.h"

class Fuelbar : public Entity{
public:
    using Entity::Entity;
    void render(float fuel){
        setCurrentFrameIndex((int)(100 - fuel) * 8 / 100);
        Entity::render();
    }
};