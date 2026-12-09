# scop42
42 project

# Run docker container

To run a Docker container from a local image tagged `cpp:latest` with interactive shell, use:

```bash
docker build -t cpp-glfw .
docker run --rm -it -v "${PWD}:/scop42" cpp-glfw:latest
```

- `-rm` remove container on exit
- `-i` keeps stdin open
- `-t` allocates a TTY
- `-v` mounts current dir to `/scop42`

# Ubuntu

```bash
sudo apt update
sudo apt upgrade
sudo apt install build-essential \
    libglfw3-dev \
    libgl1-mesa-dev \
    libx11-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev \
    mesa-utils
```

- `build-essential` is a metapackage that pulls in everything needed for C/C++ compilation
- `libglfw3-dev`: Provides GLFW headers and the library itself.
- `libgl1-mesa-dev`: Provides the OpenGL development files (headers and `libGL`)
- `libx11-dev`, `libxrandr-dev`, `libxinerama-dev`, `libxcursor-dev`, `libxi-dev`: These are the X11 development libraries that GLFW depends on.
