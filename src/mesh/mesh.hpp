#ifndef MESH_HPP
#define MESH_HPP

#include <string>
#include <vector>

#include "vector3.hpp"

struct Vec2 {
	float u = 0.0f;
	float v = 0.0f;
};

struct Vertex {
	Vector3 position;
	Vec2 texCoord;
	Vector3 normal;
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

#endif
