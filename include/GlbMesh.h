#pragma once
#include <GLFW/glfw3.h>
#include "World.h"
#include <string>
#include <iostream>
#include <vector>

// Requires tiny_gltf.h in the include path.
// Download from: https://github.com/syoyo/tinygltf/blob/master/tiny_gltf.h
// Put it in include/ and define TINYGLTF_IMPLEMENTATION in exactly one .cpp

#define TINYGLTF_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "tiny_gltf.h"

class GlbMesh : public Object {
public:
    explicit GlbMesh(const std::string& path) {
        tinygltf::TinyGLTF loader;
        std::string err, warn;
        bool ok = loader.LoadBinaryFromFile(&model, &err, &warn, path);
        if (!warn.empty()) std::cout << "glTF warn: " << warn << "\n";
        if (!err.empty())  std::cerr << "glTF error: " << err << "\n";
        if (!ok) {
            std::cerr << "Failed to load GLB: " << path << "\n";
            return;
        }
        loaded = true;
        std::cout << "Loaded GLB: " << path
                  << " (" << model.meshes.size() << " meshes)\n";
    }

    void Render() override {
        if (!loaded) return;

        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(rotY, 0, 1, 0);
        glScalef(scale, scale, scale);

        // Minimal immediate-mode draw of first mesh (positions only)
        for (const auto& mesh : model.meshes) {
            for (const auto& prim : mesh.primitives) {
                if (prim.mode != TINYGLTF_MODE_TRIANGLES) continue;

                const auto& posAcc = model.accessors[prim.attributes.at("POSITION")];
                const auto& posView = model.bufferViews[posAcc.bufferView];
                const auto& posBuf = model.buffers[posView.buffer];
                const float* positions = reinterpret_cast<const float*>(
                    &posBuf.data[posView.byteOffset + posAcc.byteOffset]);

                glBegin(GL_TRIANGLES);
                glColor3f(0.7f, 0.8f, 0.9f);

                if (prim.indices >= 0) {
                    const auto& idxAcc = model.accessors[prim.indices];
                    const auto& idxView = model.bufferViews[idxAcc.bufferView];
                    const auto& idxBuf = model.buffers[idxView.buffer];
                    const unsigned char* idxData = &idxBuf.data[idxView.byteOffset + idxAcc.byteOffset];

                    for (size_t i = 0; i < idxAcc.count; ++i) {
                        unsigned int idx = 0;
                        if (idxAcc.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT)
                            idx = reinterpret_cast<const uint16_t*>(idxData)[i];
                        else if (idxAcc.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT)
                            idx = reinterpret_cast<const uint32_t*>(idxData)[i];
                        else
                            idx = idxData[i];

                        const float* v = positions + idx * 3;
                        glVertex3f(v[0], v[1], v[2]);
                    }
                } else {
                    for (size_t i = 0; i < posAcc.count; ++i) {
                        const float* v = positions + i * 3;
                        glVertex3f(v[0], v[1], v[2]);
                    }
                }
                glEnd();
            }
        }

        glPopMatrix();
    }

    bool Loaded() const { return loaded; }

private:
    tinygltf::Model model;
    bool loaded = false;
};
