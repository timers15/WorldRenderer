#pragma once
#include "World.h"
#include <string>
#include <GL/gl.h>

class Exhaust : public Object {
public:
    bool  on     = false;
    float length = 2.0f;
    float width  = 0.4f;
    float scroll = 0;

    explicit Exhaust(const std::string& texturePath) {
        LoadTexture(texturePath);
    }

    void Think(float dt) override {
        if (on) scroll += dt * 4.0f;
    }

    void Render() override {
        if (!on || !tex) return;

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);
        glDepthMask(GL_FALSE);
        glColor4f(1, 0.6f, 0.2f, 0.8f);

        float w = width * 0.5f;
        glBegin(GL_QUADS);
        glTexCoord2f(0, scroll);     glVertex3f(-w, 0, 0);
        glTexCoord2f(1, scroll);     glVertex3f( w, 0, 0);
        glTexCoord2f(1, scroll+1);   glVertex3f( w, -length, 0);
        glTexCoord2f(0, scroll+1);   glVertex3f(-w, -length, 0);
        glEnd();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

private:
    GLuint tex = 0;

    void LoadTexture(const std::string& path) {
        int w, h, comp;
        unsigned char* data = stbi_load(path.c_str(), &w, &h, &comp, 4);
        if (!data) return;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glBindTexture(GL_TEXTURE_2D, 0);
        stbi_image_free(data);
    }
};
