#pragma once
#include "World.h"
#include <string>
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>

// Simple top-down starfield quad that tiles a texture
class Starfield : public Object {
public:
    Object* target = nullptr;
    float scrollX = 0, scrollY = 0;
    float scrollScale = 0.01f;

    explicit Starfield(const std::string& texturePath, float size = 100.0f, float tile = 4.0f)
        : size(size), tile(tile)
    {
        LoadTexture(texturePath);
    }

    void Think(float dt) override {
        if (!target) return;
        scrollX = target->x * scrollScale;
        scrollY = target->y * scrollScale;
	x=target->x;
	y=target->y;
    }

    void Render() override {
        if (!tex) return;

        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glColor3f(1, 1, 1);


float s = size * 0.5f;
float zz = -30.0f;   // behind the ship
glBegin(GL_QUADS);
glTexCoord2f(scrollX,        scrollY);        glVertex3f(-s, -s, zz);
glTexCoord2f(scrollX + tile, scrollY);        glVertex3f( s, -s, zz);
glTexCoord2f(scrollX + tile, scrollY + tile); glVertex3f( s,  s, zz);
glTexCoord2f(scrollX,        scrollY + tile); glVertex3f(-s,  s, zz);
glEnd();
        glBindTexture(GL_TEXTURE_2D, 0);
        glDepthMask(GL_TRUE);
        glEnable(GL_DEPTH_TEST);
    }

    void SetTile(float t) { tile = t; }
    void SetSize(float s) { size = s; }

private:
    GLuint tex = 0;
    float size;
    float tile;

    void LoadTexture(const std::string& path) {
        // Use stb_image (already in the project)
        int w, h, comp;
        unsigned char* data = stbi_load(path.c_str(), &w, &h, &comp, 4);
        if (!data) {
            std::cerr << "Starfield: failed to load " << path << "\n";
            return;
        }
glGenTextures(1, &tex);
glBindTexture(GL_TEXTURE_2D, tex);
glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

// filtering + mipmaps
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

glBindTexture(GL_TEXTURE_2D, 0);
stbi_image_free(data);
    }
};
