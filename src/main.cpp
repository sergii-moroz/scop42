#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "app.hpp"
#include "bmp.hpp"
#include "initGlfw.hpp"
#include "mesh.hpp"
#include "window.hpp"

namespace {
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const char *WINDOW_TITLE = "Scop";
const char *TEXTURE_PATH = "resources/textures/fabric080.bmp";
const char *OBJECT_DIR = "resources/objects/";
}

int main(int argc, char **argv) {
	if (argc != 2) {
		std::cerr << "Usage: ./scop <model.obj>\n";
		return EXIT_FAILURE;
	}

	try {
		Mesh mesh;
		const std::string meshPath = std::string(OBJECT_DIR) + argv[1];
		if (!mesh.loadObj(meshPath)) {
			throw std::runtime_error("Failed to load mesh: " + meshPath);
		}
		BMP textureImage(TEXTURE_PATH);

		InitGlfw glfw;
		Window window(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT);
		App app(window, mesh, textureImage);
		app.run();
	} catch (const std::exception &error) {
		std::cerr << "Error: " << error.what() << '\n';
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}
