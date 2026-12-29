#pragma once
#include "World.h"
#include "Hull.h"
#include "CWIS.h"

class Ship : public Object {
    Hull* hull = nullptr;
    CWIS* portCWIS = nullptr;
public:
    Ship() {
        auto h = std::make_unique<Hull>();
        hull = h.get();
        AddChild(std::move(h));

        auto c = std::make_unique<CWIS>();
        c->scale = 1.0f;
        c->y = 1.2f;
        portCWIS = c.get();
        AddChild(std::move(c));
    }

    void Think(float dt) override {
        Yaw(30.0f * dt);   // 30 deg/sec
    }
};
