#pragma once
#include "GameLogic.h"
#include "World.h"
#include <algorithm>

class SampleGameLogic : public GameLogic {

float targetRoll=0;
float currentRoll=0;
bool rollArm=false;

public:
    SampleGameLogic(World& world, IGameController& controller, WorldLoader& loader)
        : GameLogic(world, controller, loader) {
		ship=static_cast<Ship*>(loader["PlayShip"]);
		stars=loader["StarField"];
		
	}

    void Update(float dt) override {
        if (!ship) return;
        controller.Update();

	float rx=controller.GetAxis(IGameController::Axis::RightX);
	float ry=controller.GetAxis(IGameController::Axis::RightY);
	bool roll= (controller.IsPressed(IGameController::Button::LB)) ;
	if (!roll) ship->Heading(rx*dt*90.0);
	if (!roll || rx==0.0) rollArm=true;
	if (roll && rollArm) {
		if (rx>0) {
			if (targetRoll==1) targetRoll=0;
			else if (targetRoll==0) targetRoll=-1;
			rollArm=false;
		}
		if (rx<0) {
			if (targetRoll==-1) targetRoll=0;
			else if (targetRoll==0) targetRoll=1;
			rollArm=false;
		}
		if (ry<0) {
			targetRoll=0;
		}
	}

    // control is down
	if (ry<0&& !roll) {
		float fx, fy, fz;
		float speed=100;
		ship->GetForward(fx, fy, fz);
		ship->vx += fx * speed * dt;
		ship->vy += fy * speed * dt;
		//ship->z += fz * speed * dt;
		ship->SetThrust(true);
	} else {
		ship->SetThrust(false);
	}
	
	if (ry>0&&!roll) {
	float heading = std::atan2(-ship->vx, -ship->vy) * 57.2958f;
		float diff = heading - ship->heading;
		while (diff >  180.0f) diff -= 360.0f;
		while (diff < -180.0f) diff += 360.0f;

		float step = 90.0f * dt;
		if (diff > 0)
		    ship->Heading(std::min(step, diff));
		else if (diff < 0)
		    ship->Heading(std::max(-step, diff));
	}

	if (currentRoll!=targetRoll) {
		float dv=dt*3.0;
		if (fabs(currentRoll-targetRoll)<dv) currentRoll=targetRoll;
		if (targetRoll<currentRoll) currentRoll-=dv;
		if (targetRoll>currentRoll) currentRoll+=dv;


	}
	ship->SetRoll(currentRoll*89.9);
	ship->x+=ship->vx*dt;
	ship->y+=ship->vy*dt;


        SetupCamera();
    }

private:
    Ship* ship;
    Object* stars;

void SetupCamera() {
    if (!ship) return;
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0, 0, -20);
    glRotatef(ship->heading, 0, 0, 1);   // try +, and after the translate
    glTranslatef(-ship->x, -ship->y, -ship->z);
}

};
