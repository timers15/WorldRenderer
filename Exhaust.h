#pragma once
#include "World.h"
#include <GL/gl.h>

class Exhaust : public Object {
public:
    bool  on     = false;
    float length = 2.0f;
    float width  = 0.4f;

    void Render() override {
        if (!on) return;
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);
        glDisable(GL_TEXTURE_2D);

        float w = width * 0.5f;
        glBegin(GL_QUADS);
        glColor4f(1, 1, 0.8f, 0.9f);    glVertex3f(-w*0.3f, 0, 0);
        glColor4f(1, 0.5f, 0.1f, 0.6f); glVertex3f( w*0.3f, 0, 0);
        glColor4f(1, 0.2f, 0.0f, 0.0f); glVertex3f( w, -length, 0);
        glColor4f(1, 0.2f, 0.0f, 0.0f); glVertex3f(-w, -length, 0);
        glEnd();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
	void Think(float dt) {
		if (parent) {
		    roll = -parent->roll;   // cancel parent's roll
		    Rebuild();
		}
	};
};
