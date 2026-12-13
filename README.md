# WorldRenderer

Simple CMake project demonstrating a World that owns and renders Objects, with Xbox controller support.

## Quick build with Makefile

```bash
make          # builds the project
make edit     # opens all source files in gvim
make clean    # removes build directory
```


```bash
mkdir build && cd build
cmake ..
make
./WorldRenderer
```

Requires: `libglfw3-dev` and OpenGL.

```bash
sudo apt install libglfw3-dev libgl1-mesa-dev
```

## Controls
- Left stick: move the mesh
- Right stick: rotate the mesh

## GLB support

The demo loads `assets/model.glb`.

1. `make` automatically downloads `tiny_gltf.h`
2. Export a model from Blender as `.glb` and save it as `assets/model.glb`
3. `make test`


- `include/World.h` — Object base + World
- `include/ExampleObjects.h` — Triangle, CornflowerClear, and ObjMesh
- `src/main.cpp` — GLFW window, gamepad input, main loop
- `assets/cube.obj` — sample cube mesh
