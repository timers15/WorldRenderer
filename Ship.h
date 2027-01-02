#pragma once
#include "World.h"
#include "Hull.h"
#include "CWIS.h"
#include "Exhaust.h"

class Ship : public Object {
    Hull* hull = nullptr;
    CWIS* starCWIS = nullptr;
	CWIS *portCWIS=nullptr;
	Exhaust *exhaust=nullptr;
public:
    Ship() {
        auto h = std::make_unique<Hull>();
        hull = h.get();
        AddChild(std::move(h));

        auto c = std::make_unique<CWIS>();
        c->scale = 1.0f;
        //c->y = 1.2f;
	//c->x=-0.8;
	c->Yaw(90.0);
	c->setCenter(90.0);
	float x,y,z;
	if (hull->GetMarker("starCWISBase",x,y,z)) {
		c->x=x;
		c->y=y;
		c->z=z;
		
	} else {
		printf("no CWIS Base marker\n");
		exit(1);
	}
        starCWIS = c.get();
        AddChild(std::move(c));

        c = std::make_unique<CWIS>();
        c->scale = 1.0f;
	c->Yaw(270.0);
	c->setCenter(270.0);
	c->x=-x;
	c->y=y;
	c->z=z;
		
        portCWIS = c.get();
        AddChild(std::move(c));


	auto em=std::make_unique<Exhaust>();
	em->scale=15.0;
	exhaust=em.get();
	exhaust->on=true;
	if (hull->GetMarker("engine",x,y,z)) {
		em->x=x;
		em->y=y;
		em->z=z;
	}
	AddChild(std::move(em));
    }

	void SetThrust(bool f) {
		exhaust->on=f;
	}
    void Think(float dt) override {
    }
};
