#pragma once
#include "World.h"
#include "Hull.h"
#include "CWIS.h"

class Ship : public Object {
    Hull* hull = nullptr;
    CWIS* starCWIS = nullptr;
	CWIS *portCWIS=nullptr;
public:
    Ship() {
        auto h = std::make_unique<Hull>();
        hull = h.get();
        AddChild(std::move(h));

        auto c = std::make_unique<CWIS>();
        c->scale = 1.0f;
        //c->y = 1.2f;
	//c->x=-0.8;
	//c->Yaw(90.0);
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

	/*
        c = std::make_unique<CWIS>();
        c->scale = 1.0f;
	c->Yaw(270.0);
	c->setCenter(270.0);
	c->x=-x;
	c->y=y;
	c->z=z;
		
        portCWIS = c.get();
        AddChild(std::move(c));
	*/
    }

    void Think(float dt) override {
        //Yaw(30.0f * dt);   // 30 deg/sec
    }
};
