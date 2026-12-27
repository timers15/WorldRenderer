// GameLogic.h
#pragma once
#include "World.h"
#include "IGameController.h"

class GameLogic {
public:
    GameLogic(World& world, IGameController& controller)
        : world(world), controller(controller) {}

    virtual ~GameLogic() = default;

    virtual void Update(float dt) = 0;

protected:
    World& world;
    IGameController& controller;
};
