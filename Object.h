
#pragma once
#include <memory>
#include <vector>
#include <string>
#include <cmath>

struct Quat {
    float w = 1, x = 0, y = 0, z = 0;

    static Quat FromAxisAngle(float ax, float ay, float az, float angleRad) {
        float half = angleRad * 0.5f;
        float s = std::sin(half);
        return { std::cos(half), ax * s, ay * s, az * s };
    }

    Quat operator*(const Quat& o) const {
        return {
            w*o.w - x*o.x - y*o.y - z*o.z,
            w*o.x + x*o.w + y*o.z - z*o.y,
            w*o.y - x*o.z + y*o.w + z*o.x,
            w*o.z + x*o.y - y*o.x + z*o.w
        };
    }

    void Normalize() {
        float len = std::sqrt(w*w + x*x + y*y + z*z);
        if (len > 0.0001f) { w /= len; x /= len; y /= len; z /= len; }
    }
};

class Object {
public:
    virtual ~Object() = default;
    virtual void Render() = 0;

    float x = 0, y = 0, z = 0;
    Quat rot;
    float scale = 1.0f;

    // Optional hierarchy
    Object* parent = nullptr;
    std::vector<Object*> children;

    void AddChild(Object* child) {
        child->parent = this;
        children.push_back(child);
    }
};

class World {
public:
    void Add(std::unique_ptr<Object> obj) {
        objects.push_back(std::move(obj));
    }

    void Render() {
        for (auto& obj : objects) {
            obj->Render();
        }
    }

    void Clear() { objects.clear(); }
    size_t Count() const { return objects.size(); }

private:
    std::vector<std::unique_ptr<Object>> objects;
};

