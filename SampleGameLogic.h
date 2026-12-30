#pragma once
#include "GameLogic.h"
#include "World.h"

class SampleGameLogic : public GameLogic {
public:
    SampleGameLogic(World& world, IGameController& controller, Object* mesh)
        : GameLogic(world, controller), mesh(mesh) {
	}

    void Update(float dt) override {
        if (!mesh) return;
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
	mesh->Yaw(rx*dt*10.0);
        SetupCamera();
    }

private:
    Object* mesh;

    void SetupCamera() {
        if (!mesh) return;
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(mesh->x, mesh->y, -20.0f);
        glRotatef(90, 1, 0, 0);

        Quat inv = mesh->rot;
        inv.x = -inv.x; inv.y = -inv.y; inv.z = -inv.z;
        float w = inv.w, x = inv.x, y = inv.y, z = inv.z;
        float m[16] = {
            1 - 2*(y*y + z*z),  2*(x*y - w*z),      2*(x*z + w*y),      0,
            2*(x*y + w*z),      1 - 2*(x*x + z*z),  2*(y*z - w*x),      0,
            2*(x*z - w*y),      2*(y*z + w*x),      1 - 2*(x*x + y*y),  0,
            0,                  0,                  0,                  1
        };
        glMultMatrixf(m);
        glTranslatef(-mesh->x, -mesh->y, -mesh->z);
    }
};
