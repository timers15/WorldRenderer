// WorldLoader.h
#pragma once
#include "World.h"
#include <memory>
#include <string>
#include <unordered_map>

class WorldLoader {
public:
    virtual ~WorldLoader() = default;
    virtual void Load(World& world) = 0;

    void Register(const std::string& name, Object* obj) {
        named[name] = obj;
    }

    Object* operator[](const std::string& name) const {
        auto it = named.find(name);
        return it != named.end() ? it->second : nullptr;
    }

protected:
    std::unordered_map<std::string, Object*> named;
};
