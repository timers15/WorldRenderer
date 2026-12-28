#pragma once
#include <GLFW/glfw3.h>
#include "World.h"
#include <array>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Triangle : public Object {
public:
    void Render() override {
        glBegin(GL_TRIANGLES);
        glColor3f(1.0f, 0.0f, 0.0f); glVertex2f(-0.5f, -0.5f);
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f( 0.5f, -0.5f);
        glColor3f(0.0f, 0.0f, 1.0f); glVertex2f( 0.0f,  0.5f);
        glEnd();
    }
};

class CornflowerClear : public Object {
public:
    void Render() override {
        glClearColor(0.39f, 0.58f, 0.93f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
};

// Simple OBJ loader (supports v and f; triangulates quads)
class ObjMesh : public Object {
public:
    explicit ObjMesh(const std::string& path) {
        if (!Load(path)) {
            std::cerr << "Failed to load OBJ: " << path << "\n";
        }
    }

    void Render() override {
        if (indices.empty()) return;

        glPushMatrix();
        glTranslatef(x, y, z);

        // Quaternion to matrix
        float w = rot.w, xq = rot.x, yq = rot.y, zq = rot.z;
        float m[16] = {
            1 - 2*(yq*yq + zq*zq),  2*(xq*yq - w*zq),      2*(xq*zq + w*yq),      0,
            2*(xq*yq + w*zq),      1 - 2*(xq*xq + zq*zq),  2*(yq*zq - w*xq),      0,
            2*(xq*zq - w*yq),      2*(yq*zq + w*xq),      1 - 2*(xq*xq + yq*yq),  0,
            0,                      0,                      0,                      1
        };
        glMultMatrixf(m);

        glScalef(scale, scale, scale);

        glBegin(GL_TRIANGLES);
        glColor3f(0.8f, 0.8f, 0.9f);
        for (size_t i = 0; i < indices.size(); i += 3) {
            for (int j = 0; j < 3; ++j) {
                unsigned int idx = indices[i + j];
                if (idx < positions.size()) {
                    const auto& p = positions[idx];
                    glVertex3f(p[0], p[1], p[2]);
                }
            }
        }
        glEnd();

        glPopMatrix();
    }

private:
    bool Load(const std::string& path) {
        std::ifstream file(path);
        if (!file) return false;

        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string type;
            iss >> type;

            if (type == "v") {
                float x, y, z;
                iss >> x >> y >> z;
                positions.push_back({x, y, z});
            }
            else if (type == "f") {
                std::vector<unsigned int> face;
                std::string token;
                while (iss >> token) {
                    // Handle "v", "v/vt", "v/vt/vn", "v//vn"
                    size_t slash = token.find('/');
                    unsigned int idx = std::stoi(token.substr(0, slash)) - 1; // OBJ is 1-based
                    face.push_back(idx);
                }
                // Triangulate (fan)
                for (size_t i = 1; i + 1 < face.size(); ++i) {
                    indices.push_back(face[0]);
                    indices.push_back(face[i]);
                    indices.push_back(face[i + 1]);
                }
            }
        }
        return !positions.empty() && !indices.empty();
    }

    std::vector<std::array<float, 3>> positions;
    std::vector<unsigned int> indices;
public:
    // expose so main can check if load succeeded
    bool Loaded() const { return !indices.empty(); }
};

