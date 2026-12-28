// WorldLoader.h
#pragma once
#include "World.h"
#include <memory>

class WorldLoader {
public:
    virtual ~WorldLoader() = default;
    virtual void Load(World& world) = 0;
};
