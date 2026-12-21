#include "mesh.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

Mesh::Mesh() = default;
Mesh::~Mesh() = default;

bool Mesh::loadObj(const std::string &filepath) {
	vertices_.clear();
	indecies_.clear();

	std::ifstream file(filepath);
	if (!file.is_open()) {
		std::cerr << "Error: Could not open OBJ file: " << filepath << std::endl;
		return false;
	}

	std::vector<Vec3> tempPositions;
	std::vector<Vec2> tempTexCoors;
	std::vector<bool> vertexHasTexCoords;
	std::unordered_map<uint64_t, unsigned int> uniqueVertexMap;
	unsigned int faceId = 0;

	std::string line;
	while (std::getline(file, line)) {
		size_t commentPos = line.find('#');
		if (commentPos != std::string::npos) {
			line.erase(commentPos);
		}

		std::istringstream iss(line);
		std::string keyword;
		if (!(iss >> keyword)) {
			continue;
		}

		if (keyword == "v") {
			Vec3 pos{};
			if (iss >> pos.x >> pos.y >> pos.z) {
				tempPositions.push_back(pos);
			}
		} else if (keyword == "vt") {
			Vec2 uv{};
			if (iss >> uv.u) {
				iss >> uv.v;
				tempTexCoors.push_back(uv);
			}
		} else if (keyword == "f") {
			uniqueVertexMap.clear();
			std::vector<unsigned int> faceIndeces;
			std::string token;

			while (iss >> token) {
				IndexPair pair = parseFaceToken(token, tempPositions.size(), tempTexCoors.size());
				if (pair.posIdx < 0 || static_cast<size_t>(pair.posIdx) >= tempPositions.size()) continue;

				// Pack two 32-bit ints into one 64-bit key for fast lookup
				uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(pair.posIdx)) << 32) |
					static_cast<uint32_t>(pair.uvIdx);

				auto it = uniqueVertexMap.find(key);
				if (it != uniqueVertexMap.end()) {
					faceIndeces.push_back(it->second);
				} else {
					Vertex vert{};
					vert.position = tempPositions[pair.posIdx];
					vert.faceId = faceId;
					const bool hasTexCoord =
						pair.uvIdx >= 0 && static_cast<size_t>(pair.uvIdx) < tempTexCoors.size();
					if (hasTexCoord) {
						vert.texCoord = tempTexCoors[pair.uvIdx];
					}

					unsigned int newIndex = static_cast<unsigned int>(vertices_.size());
					vertices_.push_back(vert);
					vertexHasTexCoords.push_back(hasTexCoord);
					uniqueVertexMap[key] = newIndex;
					faceIndeces.push_back(newIndex);
				}
			} // while end

			if (faceIndeces.size() >= 3) {
				const Vec3 &origin = vertices_[faceIndeces[0]].position;
				const Vec3 &point1 = vertices_[faceIndeces[1]].position;
				const Vec3 &point2 = vertices_[faceIndeces[2]].position;
				Vec3 edge1;
				edge1.x = point1.x - origin.x;
				edge1.y = point1.y - origin.y;
				edge1.z = point1.z - origin.z;
				Vec3 edge2;
				edge2.x = point2.x - origin.x;
				edge2.y = point2.y - origin.y;
				edge2.z = point2.z - origin.z;
				Vec3 normal;
				normal.x = edge1.y * edge2.z - edge1.z * edge2.y;
				normal.y = edge1.z * edge2.x - edge1.x * edge2.z;
				normal.z = edge1.x * edge2.y - edge1.y * edge2.x;
				const float normalLength = std::sqrt(
					normal.x * normal.x
					+ normal.y * normal.y
					+ normal.z * normal.z);
				if (normalLength > 0.0f) {
					normal.x /= normalLength;
					normal.y /= normalLength;
					normal.z /= normalLength;
				} else {
					normal.x = 0.0f;
					normal.y = 0.0f;
					normal.z = 1.0f;
				}
				for (unsigned int vertexIndex : faceIndeces) {
					vertices_[vertexIndex].normal = normal;
				}
			}

			// fan triangulation for triangles (3) and quads/n-gons (4+)
			for (size_t i = 1; i+1 < faceIndeces.size(); i++) {
				indecies_.push_back(faceIndeces[0]);
				indecies_.push_back(faceIndeces[i]);
				indecies_.push_back(faceIndeces[i+1]);
			}
			++faceId;
		}
	} // while end

	if (!vertices_.empty()
		&& std::find(vertexHasTexCoords.begin(), vertexHasTexCoords.end(), false) != vertexHasTexCoords.end()) {
		Vec3 minimum = vertices_.front().position;
		Vec3 maximum = vertices_.front().position;
		for (const Vertex &vertex : vertices_) {
			minimum.x = std::min(minimum.x, vertex.position.x);
			minimum.y = std::min(minimum.y, vertex.position.y);
			minimum.z = std::min(minimum.z, vertex.position.z);
			maximum.x = std::max(maximum.x, vertex.position.x);
			maximum.y = std::max(maximum.y, vertex.position.y);
			maximum.z = std::max(maximum.z, vertex.position.z);
		}

		const float extents[] = {
			maximum.x - minimum.x,
			maximum.y - minimum.y,
			maximum.z - minimum.z
		};
		int uAxis = 0;
		int vAxis = 1;
		if (extents[vAxis] > extents[uAxis]) {
			std::swap(uAxis, vAxis);
		}
		if (extents[2] > extents[uAxis]) {
			vAxis = uAxis;
			uAxis = 2;
		} else if (extents[2] > extents[vAxis]) {
			vAxis = 2;
		}

		const auto component = [](const Vec3 &position, int axis) {
			if (axis == 0) return position.x;
			if (axis == 1) return position.y;
			return position.z;
		};
		const float uMin = component(minimum, uAxis);
		const float vMin = component(minimum, vAxis);
		const float uExtent = extents[uAxis];
		const float vExtent = extents[vAxis];

		for (size_t i = 0; i < vertices_.size(); ++i) {
			if (vertexHasTexCoords[i]) {
				continue;
			}
			vertices_[i].texCoord.u = uExtent > 0.0f
				? (component(vertices_[i].position, uAxis) - uMin) / uExtent
				: 0.0f;
			vertices_[i].texCoord.v = vExtent > 0.0f
				? (component(vertices_[i].position, vAxis) - vMin) / vExtent
				: 0.0f;
		}
	}

	return !vertices_.empty() && !indecies_.empty();
}

int Mesh::resolveIndex(const std::string &str, size_t listeSize) {
	if (str.empty()) return -1;
	int idx = std::stoi(str);
	return (idx < 0) ? static_cast<int>(listeSize) + idx : idx - 1;
}

IndexPair Mesh::parseFaceToken(const std::string &token, size_t posCount, size_t uvCount) {
	IndexPair result;
	size_t firstSlash = token.find('/');

	if (firstSlash == std::string::npos) {
		result.posIdx = resolveIndex(token, posCount);
	} else {
		result.posIdx = resolveIndex(token.substr(0, firstSlash), posCount);

		size_t secondSlash = token.find('/', firstSlash + 1);
		std::string uvStr = (secondSlash == std::string::npos)
				? token.substr(firstSlash + 1)
				: token.substr(firstSlash + 1, secondSlash - firstSlash - 1);

		result.uvIdx = resolveIndex(uvStr, uvCount);
	}
	return result;
}

const std::vector<Vertex>& Mesh::getVertices() const {
	return this->vertices_;
}

const std::vector<unsigned int>& Mesh::getIndices() const {
	return this->indecies_;
}
