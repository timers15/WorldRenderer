// SampleGame.h
#pragma once
#include "WorldLoader.h"
#include "GlbMesh.h"
#include "ExampleObjects.h"

class SampleGame : public WorldLoader {
public:
    void Load(World& world) override {
        world.Add(std::make_unique<CornflowerClear>());

        auto mesh = std::make_unique<GlbMesh>("assets/model.glb");
        if (!mesh->Loaded())
            mesh = std::make_unique<GlbMesh>("../assets/model.glb");
        mesh->scale = 1.0f;
        // store pointer if you need to control it later

	auto child=std::make_unique<GlbMesh>("assets/model.glb");
	child->x=0.5;
	child->scale=0.3;
	mesh->AddChild(std::move(child));
        playerMesh = mesh.get();
        world.Add(std::move(mesh));
    }

    GlbMesh* GetPlayerMesh() const { return playerMesh; }

private:
    GlbMesh* playerMesh = nullptr;
};
