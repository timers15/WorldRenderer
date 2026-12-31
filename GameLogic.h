// GameLogic.h
#pragma once
#include "World.h"
#include "IGameController.h"
#include "WorldLoader.h"

class GameLogic {
public:
    GameLogic(World& world, IGameController& controller, WorldLoader& loader)
        : world(world), controller(controller), loader(loader) {}

    virtual ~GameLogic() = default;

    virtual void Update(float dt) = 0;

protected:
    World& world;
    IGameController& controller;
    WorldLoader& loader;
};
