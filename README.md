# scop42

`scop42` is a small C++11 and OpenGL program for viewing 3D models in Wavefront OBJ format. It was made as a learning project to explore model loading, transformations, cameras, textures, and shaders.

## Features

- Load an OBJ model and display it with perspective projection.
- Move the camera and translate or rotate the model.
- Show differently colored faces or toggle flat grayscale directional lighting.
- Blend a texture smoothly on and off.
- Generate simple planar UV coordinates when the model does not provide texture coordinates.

## Required packages

Install these packages on the host machine. The list is for Ubuntu or Debian-based systems; when using a different Python version, install the matching `python3.x-venv` package instead of `python3.10-venv`.

```bash
sudo apt update
sudo apt install build-essential \
    libglfw3-dev \
    libgl1-mesa-dev \
    libx11-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev \
    mesa-utils \
    python3.10-venv
```

These packages provide the C++ compiler, OpenGL and GLFW development files, the X11 libraries used by GLFW, and Python's virtual-environment support. The project also needs a working OpenGL display. On Windows with WSL, use WSLg or another configured X/graphics server.

## Build

Run these commands from the project root:

```bash
make
```

On the first build, the Makefile creates a local `.venv`, installs the `glad` generator, and generates the OpenGL loader in `external/glad`. Internet access is needed during this first-time setup to download the OpenGL specification. Later builds reuse the generated files.

To remove compiled object files and rebuild them:

```bash
make clean
make
```

## Run

The program takes the filename of an OBJ model in `resources/objects/`:

```bash
./scop 42.obj
```

Other included models are `teapot.obj`, `teapot2.obj`, and `trex.obj`. Run the command from the project root; shader, model, and texture paths are relative to that directory. To try another model, place its OBJ file in `resources/objects/` and pass its filename.

The texture is currently selected in `src/main.cpp` and defaults to `resources/textures/fabric080.bmp`. The BMP loader supports uncompressed 24-bit BMP images with a 40-byte DIB header.

## Controls

| Keys | Action |
| --- | --- |
| **W / S** | Move camera forward / backward |
| **A / D** | Move camera left / right |
| **Left Ctrl / Left Shift** | Move camera up / down |
| **Arrow keys** | Translate model along X and Y |
| **Right Ctrl / Right Shift** | Translate model along Z |
| **Delete / Page Down** | Rotate model around Y |
| **Home / End** | Rotate model around X |
| **Insert / Page Up** | Rotate model around Z |
| **R** | Reset model translation and rotation |
| **G** | Toggle face colors / grayscale lighting |
| **T** | Blend the texture on or off |
| **Esc** | Close the window |

## Model loading notes

The OBJ loader reads vertex positions (`v`), texture coordinates (`vt`), and polygon faces (`f`). Faces with more than three vertices are triangulated. Other OBJ data, including material libraries and supplied normals, is not used. If texture coordinates are missing, the program projects the model onto the two largest axes of its bounding box to create simple UV coordinates.

## Project layout

- `src/mesh/` — OBJ parsing, vertex data, normals, and fallback UVs
- `src/transform/` — vector and matrix math, model transformations
- `src/camera/` — camera position and view matrix
- `src/app/` — OpenGL buffers, rendering, and keyboard input
- `src/window/` — GLFW window and OpenGL initialization
- `src/shader/` — shader file loading, compilation, and uniforms
- `resources/shaders/` — vertex and fragment shaders
- `resources/objects/` — included OBJ models
- `resources/textures/` — BMP images
