#pragma once
#include <memory>
#include <vector>
#include <string>
#include <cmath>
#include <GLFW/glfw3.h>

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
    virtual void Render() {}
    virtual void Think(float dt) {}

    float x = 0, y = 0, z = 0;
    Quat rot;
    float scale = 1.0f;
    Quat modelAxis;

void GetForward(float& fx, float& fy, float& fz) const {
    Quat q = rot * modelAxis;
    float w = q.w, x = q.x, y = q.y, z = q.z;
    // third column of the rotation matrix = local +Z in world
    fx =  2*(x*z + w*y);
    fy =  2*(y*z - w*x);
    fz =  1 - 2*(x*x + y*y);
    // we want local -Z
    fx = -fx;
    fy = -fy;
    fz = -fz;
}
// in Object
virtual bool GetMarker(const std::string& name, float& x, float& y, float& z) {
        for (auto& child : children) {
            if (child->GetMarker(name, x, y, z))
                return true;
        }
        return false;
    }


    void SetModelAxis(float yawDeg, float pitchDeg, float rollDeg) {
        float y = yawDeg   * 0.0174533f;
        float p = pitchDeg * 0.0174533f;
        float r = rollDeg  * 0.0174533f;
        Quat qy = Quat::FromAxisAngle(0, 1, 0, y);
        Quat qp = Quat::FromAxisAngle(1, 0, 0, p);
        Quat qr = Quat::FromAxisAngle(0, 0, 1, r);
        modelAxis = qy * qp * qr;
        modelAxis.Normalize();
    }

    // Absolute (degrees)
    void SetYawPitchRoll(float yawDeg, float pitchDeg, float rollDeg) {
        float y = yawDeg   * 0.0174533f;
        float p = pitchDeg * 0.0174533f;
        float r = rollDeg  * 0.0174533f;
        Quat qy = Quat::FromAxisAngle(0, 1, 0, y);
        Quat qp = Quat::FromAxisAngle(1, 0, 0, p);
        Quat qr = Quat::FromAxisAngle(0, 0, 1, r);
        rot = qy * qp * qr;
        rot.Normalize();
    }
    void SetYaw(float deg)   { SetYawPitchRoll(deg, GetPitch(), GetRoll()); }
    void SetPitch(float deg) { SetYawPitchRoll(GetYaw(), deg, GetRoll()); }
    void SetRoll(float deg)  { SetYawPitchRoll(GetYaw(), GetPitch(), deg); }

    // Incremental (degrees)
    void Yaw(float deg)   { RotateLocal(0, 1, 0, deg * 0.0174533f); }
    void Pitch(float deg) { RotateLocal(1, 0, 0, deg * 0.0174533f); }
    void Roll(float deg)  { RotateLocal(0, 0, 1, deg * 0.0174533f); }

    void YawWorld(float deg)   { RotateWorld(0, 1, 0, deg * 0.0174533f); }
    void PitchWorld(float deg) { RotateWorld(1, 0, 0, deg * 0.0174533f); }
    void RollWorld(float deg)  { RotateWorld(0, 0, 1, deg * 0.0174533f); }

    void RotateLocal(float ax, float ay, float az, float rad) {
        Quat q = Quat::FromAxisAngle(ax, ay, az, rad);
        rot = q * rot;          // local (follows current orientation)
        rot.Normalize();
    }

    void RotateWorld(float ax, float ay, float az, float rad) {
        Quat q = Quat::FromAxisAngle(ax, ay, az, rad);
        rot = rot * q;          // world (fixed axes)
        rot.Normalize();
    }

    // Getters (degrees)
    float GetYaw() const {
        return std::atan2(2*(rot.w*rot.y + rot.x*rot.z),
                          1 - 2*(rot.y*rot.y + rot.z*rot.z)) * 57.2958f;
    }
    float GetPitch() const {
        float sp = 2*(rot.w*rot.x - rot.y*rot.z);
        if (sp > 1) sp = 1; else if (sp < -1) sp = -1;
        return std::asin(sp) * 57.2958f;
    }
    float GetRoll() const {
        return std::atan2(2*(rot.w*rot.z + rot.x*rot.y),
                          1 - 2*(rot.x*rot.x + rot.z*rot.z)) * 57.2958f;
    }

    Object* parent = nullptr;
    std::vector<std::unique_ptr<Object>> children;

    template<typename T>
    void AddChild(std::unique_ptr<T> child) {
        static_assert(std::is_base_of<Object, T>::value, "T must derive from Object");
        child->parent = this;
        children.push_back(std::move(child));
    }

    void ThinkAll(float dt) {
        Think(dt);
        for (auto& c : children) c->ThinkAll(dt);
    }

    void RenderAll() {
        glPushMatrix();
        ApplyLocalTransform();
        Render();
        for (auto& c : children) c->RenderAll();
        glPopMatrix();
    }

protected:
    void ApplyLocalTransform() {
        glTranslatef(x, y, z);

        Quat q = rot * modelAxis;
        float w = q.w, xq = q.x, yq = q.y, zq = q.z;
        float m[16] = {
            1 - 2*(yq*yq + zq*zq),  2*(xq*yq - w*zq),      2*(xq*zq + w*yq),      0,
            2*(xq*yq + w*zq),      1 - 2*(xq*xq + zq*zq),  2*(yq*zq - w*xq),      0,
            2*(xq*zq - w*yq),      2*(yq*zq + w*xq),      1 - 2*(xq*xq + yq*yq),  0,
            0,                      0,                      0,                      1
        };
        glMultMatrixf(m);
        glScalef(scale, scale, scale);
    }
};

class World {
public:
    void Add(std::unique_ptr<Object> obj) {
        roots.push_back(std::move(obj));
    }

    void Think(float dt) {
        for (auto& obj : roots) obj->ThinkAll(dt);
    }

    void Render() {
        for (auto& obj : roots) obj->RenderAll();
    }

    void Clear() { roots.clear(); }
    size_t Count() const { return roots.size(); }

private:
    std::vector<std::unique_ptr<Object>> roots;
};
