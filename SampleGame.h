// SampleGame.h
#pragma once
#include "WorldLoader.h"
#include "GlbMesh.h"
#include "ExampleObjects.h"
#include "Ship.h"
#include "Starfield.h"

class SampleGame : public WorldLoader {
private:
    Object* playerShip = nullptr;
	Starfield* starfield=nullptr;
	Exhaust* exhaust=nullptr;
public:
    void Load(World& world) override {
		auto stars = std::make_unique<Starfield>("assets/stars.jpg", 200.0f, 8.0f);
		stars->z = -20.0f;
		stars->name = "stars";
		starfield = stars.get();
		Register("StarField", starfield);
		world.Add(std::move(stars));

        auto mesh = std::make_unique<Ship>();
        mesh->name = "player";
        mesh->scale = 0.2f;
        playerShip = mesh.get();
        Register("PlayShip", playerShip);
        world.Add(std::move(mesh));
	starfield->target=playerShip;

	

    }

    Object* GetPlayerShip() const { return playerShip; }
	Object *GetStarField() const { return starfield; }

};
