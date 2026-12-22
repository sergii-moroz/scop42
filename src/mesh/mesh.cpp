#include "mesh.hpp"

#include <algorithm>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

Mesh::Mesh() = default;
Mesh::~Mesh() = default;

bool Mesh::loadObj(const std::string &filepath) {
	vertices_.clear();
	indecies_.clear();

	std::ifstream file(filepath);
	if (!file.is_open()) {
		throw std::runtime_error("Could not open OBJ file: " + filepath);
	}

	std::vector<Vector3> tempPositions;
	std::vector<Vec2> tempTexCoors;
	std::vector<bool> vertexHasTexCoords;
	std::unordered_map<uint64_t, unsigned int> uniqueVertexMap;
	unsigned int faceId = 0;

	std::string line;
	size_t lineNumber = 0;
	while (std::getline(file, line)) {
		++lineNumber;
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
			Vector3 pos;
			if (!(iss >> pos.x >> pos.y >> pos.z)) {
				throw std::runtime_error(
					"Invalid vertex position in OBJ '" + filepath + "' at line "
					+ std::to_string(lineNumber));
			}
			tempPositions.push_back(pos);
		} else if (keyword == "vt") {
			Vec2 uv{};
			std::string coordinate;
			if (!(iss >> coordinate)) {
				throw std::runtime_error(
					"Invalid texture coordinate in OBJ '" + filepath + "' at line "
					+ std::to_string(lineNumber));
			}
			std::istringstream uStream(coordinate);
			if (!(uStream >> uv.u) || uStream.peek() != std::char_traits<char>::eof()) {
				throw std::runtime_error(
					"Invalid texture coordinate in OBJ '" + filepath + "' at line "
					+ std::to_string(lineNumber));
			}
			if (iss >> coordinate) {
				std::istringstream vStream(coordinate);
				if (!(vStream >> uv.v)
					|| vStream.peek() != std::char_traits<char>::eof()) {
					throw std::runtime_error(
						"Invalid texture coordinate in OBJ '" + filepath + "' at line "
						+ std::to_string(lineNumber));
				}
			}
			tempTexCoors.push_back(uv);
		} else if (keyword == "f") {
			uniqueVertexMap.clear();
			std::vector<unsigned int> faceIndeces;
			std::string token;

			while (iss >> token) {
				IndexPair pair;
				try {
					pair = parseFaceToken(token, tempPositions.size(), tempTexCoors.size());
				} catch (const std::invalid_argument &error) {
					throw std::runtime_error(
						"Invalid face index in OBJ '" + filepath + "' at line "
						+ std::to_string(lineNumber) + ": " + error.what());
				} catch (const std::out_of_range &error) {
					throw std::runtime_error(
						"Face index out of range in OBJ '" + filepath + "' at line "
						+ std::to_string(lineNumber) + ": " + error.what());
				}
				if (pair.posIdx < 0
					|| static_cast<size_t>(pair.posIdx) >= tempPositions.size()) {
					throw std::runtime_error(
						"Invalid vertex index in OBJ '" + filepath + "' at line "
						+ std::to_string(lineNumber));
				}

				// Pack two 32-bit ints into one 64-bit key for fast lookup
				uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(pair.posIdx)) << 32) |
					static_cast<uint32_t>(pair.uvIdx);

				auto it = uniqueVertexMap.find(key);
				if (it != uniqueVertexMap.end()) {
					faceIndeces.push_back(it->second);
				} else {
					if (vertices_.size()
						> static_cast<size_t>(std::numeric_limits<unsigned int>::max())) {
						throw std::runtime_error("OBJ has too many vertices: " + filepath);
					}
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

			if (faceIndeces.size() < 3) {
				throw std::runtime_error(
					"Face has fewer than three vertices in OBJ '" + filepath
					+ "' at line " + std::to_string(lineNumber));
			}
			{
				const Vector3 &origin = vertices_[faceIndeces[0]].position;
				const Vector3 &point1 = vertices_[faceIndeces[1]].position;
				const Vector3 &point2 = vertices_[faceIndeces[2]].position;
				const Vector3 normal = Vector3::cross(point1 - origin, point2 - origin);
				const float normalLength = normal.length();
				const Vector3 faceNormal = normalLength > 0.0f
					? normal / normalLength
					: Vector3(0.0f, 0.0f, 1.0f);
				for (unsigned int vertexIndex : faceIndeces) {
					vertices_[vertexIndex].normal = faceNormal;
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
	if (file.bad()) {
		throw std::runtime_error("Error reading OBJ file: " + filepath);
	}

	if (!vertices_.empty()
		&& std::find(vertexHasTexCoords.begin(), vertexHasTexCoords.end(), false) != vertexHasTexCoords.end()) {
		Vector3 minimum = vertices_.front().position;
		Vector3 maximum = vertices_.front().position;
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

		const auto component = [](const Vector3 &position, int axis) {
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
	size_t parsedLength = 0;
	const int idx = std::stoi(str, &parsedLength);
	if (parsedLength != str.size() || idx == 0) {
		throw std::invalid_argument("OBJ indices must be complete, non-zero integers");
	}
	if (listeSize > static_cast<size_t>(std::numeric_limits<int>::max())) {
		throw std::out_of_range("Too many OBJ attributes");
	}

	const long long resolvedIndex = idx < 0
		? static_cast<long long>(listeSize) + idx
		: static_cast<long long>(idx) - 1;
	if (resolvedIndex < 0
		|| static_cast<size_t>(resolvedIndex) >= listeSize) {
		throw std::out_of_range("OBJ index references an unavailable attribute");
	}
	return static_cast<int>(resolvedIndex);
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
