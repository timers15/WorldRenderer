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
		stars->z = -20.0f;
		stars->name = "stars";
		Starfield* starPtr = stars.get();
		world.Add(std::move(stars));

        auto mesh = std::make_unique<Ship>();
        mesh->name = "player";
        mesh->scale = 0.2f;
        mesh->Pitch(-89);
        player = mesh.get();
        starPtr->target = player;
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

    Object* GetPlayer() const { return player; }

private:
    Object* player = nullptr;
};
