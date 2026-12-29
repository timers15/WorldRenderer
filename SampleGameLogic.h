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

        const float moveSpeed = 2.0f;
        const float rotSpeed  = 120.0f;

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
    }

private:
    Object* mesh;
};
