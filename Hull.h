#pragma once

#include "World.h"
#include "GlbMesh.h"
class Hull : public Object {
public:
    Hull() {
	//load and add glbmesh here	
	auto mesh=std::make_unique<GlbMesh>("assets/hull.glb");
	AddChild(std::move(mesh));
	}
};
