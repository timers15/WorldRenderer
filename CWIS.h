#pragma once
#include "World.h"
#include "GlbMesh.h"

class CWIS : public Object {
public:
    CWIS() {
        auto mesh = std::make_unique<GlbMesh>("assets/cwis.glb");
        AddChild(std::move(mesh));
	mesh=std::make_unique<GlbMesh>("assets/cwisbase.glb");
	AddChild(std::move(mesh));
    }

};
