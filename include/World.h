#pragma once
#include <memory>
#include <vector>
#include <string>

class Object {
public:
    virtual ~Object() = default;
    virtual void Render() = 0;

    float x = 0, y = 0, z = 0;
    float rotY = 0;
    float scale = 1.0f;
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
