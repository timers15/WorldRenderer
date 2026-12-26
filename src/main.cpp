
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>

#include "World.h"
#include "ExampleObjects.h"
#include "XboxController.h"
#include "GlbMesh.h"

void Setup3D() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = 1280.0f / 720.0f;
    glFrustum(-aspect, aspect, -1.0, 1.0, 1.5, 20.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -4.0f);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    GLFWwindow* window = glfwCreateWindow(1280, 720, "World Renderer", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    Setup3D();
    glEnable(GL_DEPTH_TEST);

    World world;
    world.Add(std::make_unique<CornflowerClear>());

    auto meshPtr = std::make_unique<GlbMesh>("assets/model.glb");
    GlbMesh* mesh = meshPtr.get();
    if (!mesh->Loaded()) {
        meshPtr = std::make_unique<GlbMesh>("../assets/model.glb");
        mesh = meshPtr.get();
    }
    mesh->scale = 1.0f;
    world.Add(std::move(meshPtr));

    XboxController controller;

    std::cout << "World has " << world.Count() << " objects.\n";
    std::cout << "Left stick: move | Right stick: rotate\n";

    const float moveSpeed = 2.0f;
    const float rotSpeed = 120.0f;
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        controller.Update();
controller.Update();

mesh->x += controller.GetAxis(IGameController::Axis::LeftX) * moveSpeed * dt;
mesh->y -= controller.GetAxis(IGameController::Axis::LeftY) * moveSpeed * dt;

// Quaternion rotation from right stick
float rx = controller.GetAxis(IGameController::Axis::RightX);
float ry = controller.GetAxis(IGameController::Axis::RightY);

if (rx != 0.0f || ry != 0.0f) {
    Quat yaw   = Quat::FromAxisAngle(0, 1, 0, rx * rotSpeed * dt * 0.0174533f);
    Quat pitch = Quat::FromAxisAngle(1, 0, 0, ry * rotSpeed * dt * 0.0174533f);
    mesh->rot = yaw * mesh->rot * pitch;
    mesh->rot.Normalize();
}

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        world.Render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
