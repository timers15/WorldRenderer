#pragma once
#include <GLFW/glfw3.h>
#include "World.h"
#include <string>
#include <iostream>
#include <vector>
#include <unordered_map>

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
        LoadTextures();
        std::cout << "Loaded GLB: " << path
                  << " (" << model.meshes.size() << " meshes, "
                  << textures.size() << " textures)\n";
    }

    ~GlbMesh() {
        for (auto& [idx, tex] : textures) {
            if (tex) glDeleteTextures(1, &tex);
        }
    }

    void Render() override {
        if (!loaded) return;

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

        glEnable(GL_TEXTURE_2D);

        for (const auto& mesh : model.meshes) {
            for (const auto& prim : mesh.primitives) {
                if (prim.mode != TINYGLTF_MODE_TRIANGLES) continue;

                GLuint tex = 0;
                if (prim.material >= 0) {
                    const auto& mat = model.materials[prim.material];
                    int texIndex = mat.pbrMetallicRoughness.baseColorTexture.index;
                    if (texIndex >= 0 && textures.count(texIndex))
                        tex = textures[texIndex];
                }
                if (tex) {
                    glBindTexture(GL_TEXTURE_2D, tex);
                    glColor3f(1, 1, 1);
                } else {
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glColor3f(0.7f, 0.8f, 0.9f);
                }

                const auto& posAcc = model.accessors[prim.attributes.at("POSITION")];
                const auto& posView = model.bufferViews[posAcc.bufferView];
                const auto& posBuf = model.buffers[posView.buffer];
                const float* positions = reinterpret_cast<const float*>(
                    &posBuf.data[posView.byteOffset + posAcc.byteOffset]);

                const float* texcoords = nullptr;
                if (prim.attributes.count("TEXCOORD_0")) {
                    const auto& uvAcc = model.accessors[prim.attributes.at("TEXCOORD_0")];
                    const auto& uvView = model.bufferViews[uvAcc.bufferView];
                    const auto& uvBuf = model.buffers[uvView.buffer];
                    texcoords = reinterpret_cast<const float*>(
                        &uvBuf.data[uvView.byteOffset + uvAcc.byteOffset]);
                }

                glBegin(GL_TRIANGLES);

                auto emitVertex = [&](unsigned int idx) {
                    if (texcoords) {
                        const float* uv = texcoords + idx * 2;
                        glTexCoord2f(uv[0], uv[1]);
                    }
                    const float* v = positions + idx * 3;
                    glVertex3f(v[0], v[1], v[2]);
                };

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
                        emitVertex(idx);
                    }
                } else {
                    for (size_t i = 0; i < posAcc.count; ++i)
                        emitVertex(static_cast<unsigned int>(i));
                }

                glEnd();
            }
        }

        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    }

    bool Loaded() const { return loaded; }

private:
    void LoadTextures() {
        for (size_t i = 0; i < model.textures.size(); ++i) {
            const auto& tex = model.textures[i];
            if (tex.source < 0) continue;
            const auto& img = model.images[tex.source];
            if (img.image.empty()) continue;

            GLuint id = 0;
            glGenTextures(1, &id);
            glBindTexture(GL_TEXTURE_2D, id);

            GLenum format = (img.component == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_2D, 0, format, img.width, img.height, 0,
                         format, GL_UNSIGNED_BYTE, img.image.data());

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

            textures[static_cast<int>(i)] = id;
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    tinygltf::Model model;
    std::unordered_map<int, GLuint> textures;
    bool loaded = false;
};
