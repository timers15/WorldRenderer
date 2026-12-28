#pragma once
#include "IGameController.h"
#include <GLFW/glfw3.h>
#include <unordered_map>
#include <array>
#include <cmath>
#include <iostream>

class XboxController : public IGameController {
public:
    explicit XboxController(float deadzone = 0.15f) : deadzone(deadzone) {
        FindController();
        // Default mappings (gamepad order)
        mapAxis(Axis::LeftX,         0);
        mapAxis(Axis::LeftY,         1);
        mapAxis(Axis::RightX,        3);
        mapAxis(Axis::RightY,        4);
        mapAxis(Axis::LeftTrigger,   4);
        mapAxis(Axis::RightTrigger,  5);

        mapButton(Button::A,         0);
        mapButton(Button::B,         1);
        mapButton(Button::X,         2);
        mapButton(Button::Y,         3);
        mapButton(Button::LB,        4);
        mapButton(Button::RB,        5);
        mapButton(Button::Back,      6);
        mapButton(Button::Start,     7);
        mapButton(Button::DpadUp,    10);
        mapButton(Button::DpadRight, 11);
        mapButton(Button::DpadDown,  12);
        mapButton(Button::DpadLeft,  13);
    }

    void mapAxis(Axis a, int i) override { axisMap[a] = i; }
    void mapButton(Button b, int i) override { buttonMap[b] = i; }

    bool IsPressed(Button b) const override {
        auto it = buttonMap.find(b);
        return it != buttonMap.end() && buttons[it->second];
    }

    float GetAxis(Axis a) const override {
        auto it = axisMap.find(a);
        return it != axisMap.end() ? axes[it->second] : 0.0f;
    }

    void Update() override {
        axes.fill(0.0f);
        buttons.fill(false);

        if (joy < 0 || !glfwJoystickPresent(joy)) {
            if (glfwGetTime() - lastSearch > 1.0) {
                FindController();
                lastSearch = glfwGetTime();
            }
            return;
        }

        if (glfwJoystickIsGamepad(joy)) {
            GLFWgamepadstate state;
            if (glfwGetGamepadState(joy, &state)) {
                axes[0] = ApplyDeadzone(state.axes[GLFW_GAMEPAD_AXIS_LEFT_X]);
                axes[1] = ApplyDeadzone(state.axes[GLFW_GAMEPAD_AXIS_LEFT_Y]);
                axes[2] = ApplyDeadzone(state.axes[GLFW_GAMEPAD_AXIS_RIGHT_X]);
                axes[3] = ApplyDeadzone(state.axes[GLFW_GAMEPAD_AXIS_RIGHT_Y]);
                axes[4] = (state.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER]  + 1.0f) * 0.5f;
                axes[5] = (state.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER] + 1.0f) * 0.5f;

                for (int i = 0; i <= GLFW_GAMEPAD_BUTTON_LAST; ++i)
                    buttons[i] = state.buttons[i] == GLFW_PRESS;
            }
        } else {
            int axesCount = 0, buttonCount = 0;
            const float* rawAxes = glfwGetJoystickAxes(joy, &axesCount);
            const unsigned char* rawBtns = glfwGetJoystickButtons(joy, &buttonCount);

            if (rawAxes) {
                for (int i = 0; i < axesCount && i < (int)axes.size(); ++i)
                    axes[i] = ApplyDeadzone(rawAxes[i]);
            }
            if (rawBtns) {
                for (int i = 0; i < buttonCount && i < (int)buttons.size(); ++i)
                    buttons[i] = rawBtns[i] == GLFW_PRESS;
            }
        }
    }

    bool IsConnected() const { return joy >= 0 && glfwJoystickPresent(joy); }

private:
    void FindController() {
        joy = -1;
        for (int i = GLFW_JOYSTICK_1; i <= GLFW_JOYSTICK_LAST; ++i) {
            if (glfwJoystickPresent(i)) {
                joy = i;
                const char* name = glfwGetJoystickName(i);
                std::cout << "Controller: " << (name ? name : "unknown")
                          << " on joystick " << i << "\n";
                break;
            }
        }
    }

    float ApplyDeadzone(float v) const {
        return (std::abs(v) < deadzone) ? 0.0f : v;
    }

    int joy = -1;
    float deadzone;
    double lastSearch = 0.0;

    std::unordered_map<Axis, int> axisMap;
    std::unordered_map<Button, int> buttonMap;

    std::array<float, 16> axes{};
    std::array<bool, 32> buttons{};
};
