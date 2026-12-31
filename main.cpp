
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>

#include "World.h"
#include "ExampleObjects.h"
#include "XboxController.h"
#include "GlbMesh.h"
#include "SampleGame.h"
#include "SampleGameLogic.h"
#include "KeyboardController.h"

void Setup3D() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = 1280.0f / 720.0f;
    glFrustum(-aspect, aspect, -1.0, 1.0, 1.5, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -20.0f);
//glLoadIdentity();
//glRotatef(-90, 1, 0, 0);   // look down
//glTranslatef(0, 0, -20);   // pull back (up)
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

	SampleGame loader;
loader.Load(world);
    XboxController controller;
	KeyboardController keys(window);
	SampleGameLogic logic(world,keys,loader.GetPlayerShip());
	

    std::cout << "World has " << world.Count() << " objects.\n";
    std::cout << "Left stick: move | Right stick: rotate\n";

    const float moveSpeed = 2.0f;
    const float rotSpeed = 120.0f;
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float dt = static_cast<float>(now - lastTime);
        lastTime = now;

	logic.Update(dt);
	world.Think(dt);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        world.Render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
