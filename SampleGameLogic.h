#pragma once
#include "GameLogic.h"
#include "World.h"
#include "SampleGame.h"

class SampleGameLogic : public GameLogic {
public:
    SampleGameLogic(World& world, IGameController& controller, SampleGame& loader)
        : GameLogic(world, controller), loader(loader)) {
		ship=loader.GetPlayerShip();
	}

    void Update(float dt) override {
        if (!ship) return;
        controller.Update();

	/*
        const float moveSpeed = 2.0f;
        const float rotSpeed  = 10.0f;

        mesh->x += controller.GetAxis(IGameController::Axis::LeftX) * moveSpeed * dt;
        mesh->y -= controller.GetAxis(IGameController::Axis::LeftY) * moveSpeed * dt;

        float rx = controller.GetAxis(IGameController::Axis::RightX);
        float ry = controller.GetAxis(IGameController::Axis::RightY);
        if (rx != 0.0f || ry != 0.0f) {
            Quat yaw   = Quat::FromAxisAngle(0, 1, 0, rx * rotSpeed * dt * 0.0174533f);
            Quat pitch = Quat::FromAxisAngle(1, 0, 0, ry * rotSpeed * dt * 0.0174533f);
            mesh->rot = yaw * mesh->rot * pitch;
            mesh->rot.Normalize();
        }
	*/
	float rx=controller.GetAxis(IGameController::Axis::RightX);
	ship->Yaw(rx*dt*30.0);

	float ry=controller.GetAxis(IGameController::Axis::RightY);
	//printf("%f,%f,%f %.1f\n",ship->x,ship->y,ship->z,ship->GetYaw());
	if (ry<0) {
		float fx, fy, fz;
		float speed=10;
		ship->GetForward(fx, fy, fz);
		printf("-> %.1f,%.1f,%.1f\n",fx,fy,fz);
		ship->x += fx * speed * dt;
		ship->y += fy * speed * dt;
		ship->z += fz * speed * dt;
printf("rot w=%.2f x=%.2f y=%.2f z=%.2f  yaw=%.1f\n",
       ship->rot.w, ship->rot.x, ship->rot.y, ship->rot.z, ship->GetYaw());
	}
// after moving the ship
float tileSize = 200.0f;   // same as the starfield size
auto stars=loader.GetStarField();
stars->x = std::fmod(ship->x, tileSize);
stars->y = std::fmod(ship->y, tileSize);
        SetupCamera();
    }

private:
    SampleGame& loader;
    Object* ship;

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
