// SampleGame.h
#pragma once
#include "WorldLoader.h"
#include "GlbMesh.h"
#include "ExampleObjects.h"
#include "Ship.h"
#include "Starfield.h"

class SampleGame : public WorldLoader {
public:
    void Load(World& world) override {
		auto stars = std::make_unique<Starfield>("assets/stars.jpg", 200.0f, 8.0f);
		stars->z = -20.0f;   // behind the action
		
		starfield=stars.get();
		world.Add(std::move(stars));

        //world.Add(std::make_unique<CornflowerClear>());

        auto mesh = std::make_unique<Ship>();
        playerShip = mesh.get();
	playerShip->scale=0.2f;
	playerShip->Pitch(-89);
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
	Object *GetStarField() const { return starfield; }

private:
    Object* playerShip = nullptr;
	Object* starfield=nullptr;
};
