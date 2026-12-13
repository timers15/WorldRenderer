#pragma once
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

class XboxController {
public:
    XboxController() {
        // Find first available joystick
        for (int i = GLFW_JOYSTICK_1; i <= GLFW_JOYSTICK_LAST; ++i) {
            if (glfwJoystickPresent(i)) {
                joy = i;
                const char* name = glfwGetJoystickName(i);
                bool isPad = glfwJoystickIsGamepad(i);
                std::cout << "Controller on joystick " << i << ": "
                          << (name ? name : "unknown")
                          << (isPad ? " (gamepad)" : " (raw)") << "\n";
                break;
            }
        }
        if (joy < 0) std::cout << "No controller detected\n";
    }

    void Update() {
        leftX = leftY = rightX = 0.0f;
        if (joy < 0 || !glfwJoystickPresent(joy)) return;

        if (glfwJoystickIsGamepad(joy)) {
            GLFWgamepadstate state;
            if (glfwGetGamepadState(joy, &state)) {
                leftX  = state.axes[GLFW_GAMEPAD_AXIS_LEFT_X];
                leftY  = state.axes[GLFW_GAMEPAD_AXIS_LEFT_Y];
                rightX = state.axes[GLFW_GAMEPAD_AXIS_RIGHT_X];
            }
        } else {
            int count = 0;
            const float* axes = glfwGetJoystickAxes(joy, &count);
            if (axes && count >= 4) {
                leftX  = axes[0];
                leftY  = axes[1];
                rightX = axes[2];
            }
        }

        // Deadzone
        if (std::abs(leftX)  < 0.12f) leftX  = 0;
        if (std::abs(leftY)  < 0.12f) leftY  = 0;
        if (std::abs(rightX) < 0.12f) rightX = 0;
    }

    float leftX  = 0;
    float leftY  = 0;
    float rightX = 0;

private:
    int joy = -1;
};
