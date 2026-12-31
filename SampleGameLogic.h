#pragma once
#include "GameLogic.h"
#include "World.h"

class SampleGameLogic : public GameLogic {
public:
    SampleGameLogic(World& world, IGameController& controller, Object* mesh)
        : GameLogic(world, controller), ship(mesh) {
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
	printf("%f,%f,%f %.1f\n",ship->x,ship->y,ship->z,ship->GetYaw());
	if (ry<0) {
	/*
		float fx, fy, fz;
		float speed=1;
		ship->GetForward(fx, fy, fz);
		fx=1.0; fz=0; fy=0;
		printf("-> %.1f,%.1f,%.1f\n",fx,fy,fz);
		ship->x += fx * speed * dt;
		ship->y += fy * speed * dt;
		ship->z += fz * speed * dt;
	*/
float speed=1;
float yawRad = ship->GetYaw() * 0.0174533f;
float fx = std::sin(yawRad);
float fy = std::cos(yawRad);

ship->x += fx * speed * dt;
ship->z += -fy * speed * dt;
	}
        SetupCamera();
    }

private:
    Object* ship;

void SetupCamera() {
    if (!ship) return;
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // offset relative to ship (behind / above)
    glTranslatef(0.0f, -0.0f, -15.0f);
    glRotatef(89.9, 1, 0, 0);          // look down a bit

    // inverse rotation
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

    // inverse position last
    glTranslatef(-ship->x, -ship->y, -ship->z);
}

};
