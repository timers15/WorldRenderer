#pragma once
#include "World.h"
#include "GlbMesh.h"
#include "Timer.h"

class CWIS : public Object {
private:
	float arcLeft=0;
	float arcRight=0;	
	float center=0;
	Object *turret=nullptr;
	Timer t;
	bool rolled=false;
public:
    CWIS() {
        auto mesh = std::make_unique<GlbMesh>("assets/cwis.glb");
	turret=mesh.get();
	turret->y+=0.5;
        AddChild(std::move(mesh));
	mesh=std::make_unique<GlbMesh>("assets/cwisbase.glb");
	AddChild(std::move(mesh));
    }

	void setCLR(float c,float ld,float rd) {
		center=c;
		arcLeft=ld;
		arcRight=rd;
	}
	void setCenter(float c) {
		center=c;
	}

	void roll(bool f) {
		rolled=f;
	}

	void Think(float dt) override {
		/*
		if (rolled) {
			turret->SetPitch(89.9);		
			setCLR(center,0,360.0);
		} else {
			turret->SetPitch(0);
			setCLR(center,center-89,center+89);
		}
		*/

		
	}
};
