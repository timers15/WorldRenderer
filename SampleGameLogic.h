#pragma once
#include "GameLogic.h"
#include "World.h"

class SampleGameLogic : public GameLogic {

public:
    SampleGameLogic(World& world, IGameController& controller, WorldLoader& loader)
        : GameLogic(world, controller, loader) {
		ship=loader["PlayShip"];
		stars=loader["StarField"];
		
	}

    void Update(float dt) override {
        if (!ship) return;
        controller.Update();

	float rx=controller.GetAxis(IGameController::Axis::RightX);
	ship->Yaw(rx*dt*30.0);

	float ry=controller.GetAxis(IGameController::Axis::RightY);
	bool roll= (controller.IsPressed(IGameController::Button::LB)) ;
    // control is down
	if (ry<0&&!roll) {
		float fx, fy, fz;
		float speed=10;
		ship->GetForward(fx, fy, fz);
		ship->x += fx * speed * dt;
		ship->y += fy * speed * dt;
		//ship->z += fz * speed * dt;
		if (stars) {
			float tileSize = 200.0f;
			// texture scroll handled by Starfield::Think
		}
	}
        SetupCamera();
    }

private:
    Object* ship;
    Object* stars;

void SetupCamera() {
    if (!ship) return;
if (!ship) return;
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0, 0, -20);          // back
    glRotatef(89.9f, 1, 0, 0);        // look down

    // inverse of ship yaw (world Y)
    Quat inv = ship->rot;
    inv.x = -inv.x; inv.y = -inv.y; inv.z = -inv.z;
    float w = inv.w, x = inv.x, y = inv.y, z = inv.z;
    float m[16] = {
        1 - 2*(y*y + z*z),  2*(x*y - w*z),      2*(x*z + w*y),      0,
        2*(x*y + w*z),      1 - 2*(x*x + z*z),  2*(y*z - w*x),      0,
        2*(x*z - w*y),      2*(y*z + w*x),      1 - 2*(x*x + y*y),  0,
        0,                  0,                  0,                  1
    };
    glMultMatrixf(m);

    glTranslatef(-ship->x, -ship->y,-ship->z);
}

};
