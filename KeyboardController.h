
#pragma once
#include "IGameController.h"
#include <GLFW/glfw3.h>
#include <unordered_map>

class KeyboardController : public IGameController {
public:
	void mapAxis(Axis a, int i) override {
    // treat as negative by default; you can extend later
    axisNeg[a] = i;
}

void mapButton(Button b, int i) override {
    buttonMap[b] = i;
}
    explicit KeyboardController(GLFWwindow* win) : window(win) {
        // default mapping (change to taste)
        mapAxisKey(Axis::LeftX,  GLFW_KEY_A);          // negative
        mapAxisKey(Axis::LeftX,  GLFW_KEY_D, true);    // positive
        mapAxisKey(Axis::LeftY,  GLFW_KEY_W);
        mapAxisKey(Axis::LeftY,  GLFW_KEY_S, true);
        mapAxisKey(Axis::RightX, GLFW_KEY_LEFT);
        mapAxisKey(Axis::RightX, GLFW_KEY_RIGHT, true);
        mapAxisKey(Axis::RightY, GLFW_KEY_UP);
        mapAxisKey(Axis::RightY, GLFW_KEY_DOWN, true);
	MapButton(IGameController::Button::LB, GLFW_KEY_LEFT_CONTROL);
    }

    bool IsPressed(Button b) const override {
        auto it = buttonMap.find(b);
        if (it == buttonMap.end()) return false;
        return glfwGetKey(window, it->second) == GLFW_PRESS;
    }

    float GetAxis(Axis a) const override {
        float v = 0;
        auto neg = axisNeg.find(a);
        auto pos = axisPos.find(a);
        if (neg != axisNeg.end() && glfwGetKey(window, neg->second) == GLFW_PRESS) v -= 1;
        if (pos != axisPos.end() && glfwGetKey(window, pos->second) == GLFW_PRESS) v += 1;
        return v;
    }

    void Update() override {}   // polling is instant

    // helpers
    bool IsPressed(int key) const {
        return glfwGetKey(window, key) == GLFW_PRESS;
    }

    void MapButton(Button b, int key) { buttonMap[b] = key; }

private:
    GLFWwindow* window;
    std::unordered_map<Button, int> buttonMap;
    std::unordered_map<Axis, int> axisNeg;
    std::unordered_map<Axis, int> axisPos;

    void mapAxisKey(Axis a, int key, bool positive = false) {
        if (positive) axisPos[a] = key;
        else          axisNeg[a] = key;
    }
};
