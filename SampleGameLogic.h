#pragma once
#include "GameLogic.h"
#include "World.h"

class SampleGameLogic : public GameLogic {

float targetRoll=0;
float currentRoll=0;
bool rollArm=false;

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
	bool roll= (controller.IsPressed(IGameController::Button::LB)) ;
	if (!roll) ship->Heading(rx*dt*30.0);
	if (roll && rx!=0.0&&false) {
		ship->Roll(rx*dt*30.0);
	}
	/*
	if (!roll || rx==0.0) rollArm=true;
	if (roll && rollArm) {
		if (rx<0) {
			if (targetRoll==1) targetRoll=0;
			else if (targetRoll==0) targetRoll=-1;
			rollArm=false;
		}
		if (rx>0) {
			if (targetRoll==-1) targetRoll=0;
			else if (targetRoll==0) targetRoll=1;
			rollArm=false;
		}
		printf("%f\n",targetRoll);
	}
	*/

	float ry=controller.GetAxis(IGameController::Axis::RightY);
    // control is down
	if (ry<0) {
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

	float dr=targetRoll-currentRoll;
	if (dr!=0) {
		
	}

	//ship->SetRoll(targetRoll*89.9);

        SetupCamera();
    }

private:
    Object* ship;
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
