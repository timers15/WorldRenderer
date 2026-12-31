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

// Returns the node index, or -1 if not found
int operator[](const std::string& name) const {
    for (size_t i = 0; i < model.nodes.size(); ++i) {
        if (model.nodes[i].name == name)
            return static_cast<int>(i);
    }
    return -1;
}

// Optional: get the translation of a named node
bool GetNodePosition(const std::string& name, float& x, float& y, float& z) const {
    int idx = (*this)[name];
    if (idx < 0) return false;
    const auto& node = model.nodes[idx];
    if (node.translation.size() >= 3) {
        x = node.translation[0];
        y = node.translation[1];
        z = node.translation[2];
        return true;
    }
    x = y = z = 0;
    return true;
}
// in GlbMesh
bool GetMarker(const std::string& name, float& x, float& y, float& z) override {
        if (GetNodePosition(name, x, y, z))
            return true;
        return Object::GetMarker(name, x, y, z);
    }
    explicit GlbMesh(const std::string& path) {
        Load(path);
    }

    virtual bool Load(const std::string& path) {
        tinygltf::TinyGLTF loader;
        std::string err, warn;
        bool ok = loader.LoadBinaryFromFile(&model, &err, &warn, path);
        if (!warn.empty()) std::cout << "glTF warn: " << warn << "\n";
        if (!err.empty())  std::cerr << "glTF error: " << err << "\n";
        if (!ok) {
            std::cerr << "Failed to load GLB: " << path << "\n";
            return false;
        }
        loaded = true;
        //ConvertBlenderToOpenGL();
        LoadTextures();
        std::cout << "Loaded GLB: " << path
                  << " (" << model.meshes.size() << " meshes, "
                  << textures.size() << " textures)\n";
        return true;
    }

    ~GlbMesh() {
        for (auto& [idx, tex] : textures) {
            if (tex) glDeleteTextures(1, &tex);
        }
    }

    void Render() override {
        if (!loaded) return;

        glEnable(GL_TEXTURE_2D);

        for (const auto& mesh : model.meshes) {
            for (const auto& prim : mesh.primitives) {
                if (prim.mode != TINYGLTF_MODE_TRIANGLES) continue;

                GLuint tex = 0;
                float r = 0.7f, g = 0.8f, b = 0.9f;
                if (prim.material >= 0) {
                    const auto& mat = model.materials[prim.material];
                    int texIndex = mat.pbrMetallicRoughness.baseColorTexture.index;
                    if (texIndex >= 0 && textures.count(texIndex))
                        tex = textures[texIndex];
                    const auto& f = mat.pbrMetallicRoughness.baseColorFactor;
                    if (f.size() >= 3) { r = f[0]; g = f[1]; b = f[2]; }
                }
                if (tex) {
                    glBindTexture(GL_TEXTURE_2D, tex);
                    glColor3f(1, 1, 1);
                } else {
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glColor3f(r, g, b);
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
    }

    bool Loaded() const { return loaded; }

private:
    void ConvertBlenderToOpenGL() {
        // (x, y, z) Blender Z-up -> (x, z, -y) OpenGL Y-up
        for (auto& mesh : model.meshes) {
            for (auto& prim : mesh.primitives) {
                for (const char* attr : {"POSITION", "NORMAL"}) {
                    auto it = prim.attributes.find(attr);
                    if (it == prim.attributes.end()) continue;
                    auto& acc = model.accessors[it->second];
                    if (acc.bufferView < 0) continue;
                    auto& view = model.bufferViews[acc.bufferView];
                    auto& buf  = model.buffers[view.buffer];
                    float* data = reinterpret_cast<float*>(
                        &buf.data[view.byteOffset + acc.byteOffset]);
                    for (size_t i = 0; i < acc.count; ++i) {
                        float x = data[i*3+0];
                        float y = data[i*3+1];
                        float z = data[i*3+2];
                        data[i*3+0] = x;
                        data[i*3+1] = y;
                        data[i*3+2] = z;
                    }
                }
            }
        }
        for (auto& node : model.nodes) {
            if (node.translation.size() >= 3) {
                float x = node.translation[0];
                float y = node.translation[1];
                float z = node.translation[2];
                node.translation[0] = x;
                node.translation[1] = y;
                node.translation[2] = z;
            }
        }
    }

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
