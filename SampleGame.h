// SampleGame.h
#pragma once
#include "WorldLoader.h"
#include "GlbMesh.h"
#include "ExampleObjects.h"
#include "Hull.h"
#include "CWIS.h"

class SampleGame : public WorldLoader {
public:
    void Load(World& world) override {
        world.Add(std::make_unique<CornflowerClear>());

        auto mesh = std::make_unique<CWIS>();
        mesh->scale = 5.0f;
        playerShip = mesh.get();
        world.Add(std::move(mesh));

/*
	auto child=std::make_unique<GlbMesh>("assets/model.glb");
	child->x=1.1;
	child->scale=0.3;
	mesh->AddChild(std::move(child));
        playerMesh = mesh.get();
        world.Add(std::move(mesh));
*/
    }

    Object* GetPlayerShip() const { return playerShip; }

private:
    Object* playerShip = nullptr;
};
