#ifndef MESH_HPP
#define MESH_HPP

#include <string>
#include <vector>

struct Vec2 {
	float u = 0.0f;
	float v = 0.0f;
};

struct Vec3 {
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
};

struct Vertex {
	Vec3 position;
	Vec2 texCoord;
	Vec3 normal;
	unsigned int faceId = 0;
};

struct IndexPair {
	int posIdx = -1;
	int uvIdx = -1;
};

class Mesh {
	public:
	Mesh();
	~Mesh();

	bool loadObj(const std::string &);
	const std::vector<Vertex>& getVertices() const;
	const std::vector<unsigned int>& getIndices() const;

	private:
	static int resolveIndex(const std::string &, size_t);
	static IndexPair parseFaceToken(const std::string &, size_t, size_t);

	std::vector<Vertex> vertices_;
	std::vector<unsigned int> indecies_;
};


// struct Mesh {
// 	std::vector<Vec3> vertices;
// 	std::vector<unsigned int> indices;
// };

// Mesh loadObj(const std::string &filepath) {
// 	Mesh mesh;
// 	std::ifstream file(filepath);
// 	if (!file) {
// 		throw std::runtime_error("Could not open file");
// 	}

// 	std::string line;
// 	while (std::getline(file, line)) {
// 		// strip comments ('#') and skip empty lines
// 		size_t commentPos = line.find('#');
// 		if (commentPos != std::string::npos) {
// 			line = line.substr(0, commentPos);
// 		}

// 		std::istringstream iss(line);
// 		std::string keyword;
// 		if (!(iss >> keyword)) {
// 			continue; //empty or whitespace-only line
// 		}

// 		// parse vertex: x y z
// 		if (keyword == "v") {
// 			Vec3 v{};
// 			if (iss >> v.x >> v.y >> v.z) {
// 				mesh.vertices.push_back(v);
// 			}
// 		}

// 		// Parse faces "f v1 v2 v3 [v4 ...]"
// 		else if (keyword == "f") {
// 			std::vector<unsigned int> faceIndeces;
// 			std::string token;

// 			while (iss >> token) {
// 				int idx = parseVertexIndex(token, mesh.vertices.size());
// 				if (idx >= 0) {
// 					faceIndeces.push_back(static_cast<unsigned int>(idx));
// 				}
// 			}

// 			// Fan triangulation
// 			for (size_t i = 0; i + 1 < faceIndeces.size(); i++) {
// 				mesh.indices.push_back(faceIndeces[0]);
// 				mesh.indices.push_back(faceIndeces[i]);
// 				mesh.indices.push_back(faceIndeces[i + 1]);
// 			}
// 		}

// 		// skip any other keywords
// 	}

// 	return mesh;
// }

// int parseVertexIndex(const std::string &token, size_t currentVertexCount) {
// 	size_t slashPos = token.find('/');
// 	std::string indexStr = (slashPos == std::string::npos) ? token : token.substr(0, slashPos);

// 	int idx = std::stoi(indexStr);

// 	if (idx < 0) {
// 		return static_cast<int>(currentVertexCount) + idx;
// 	}
// 	return idx - 1;
// }

#endif
