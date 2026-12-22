#include "mesh.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace {

struct ObjLoadState {
	std::vector<Vector3> positions;
	std::vector<Vec2> texCoords;
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	std::vector<bool> vertexHasTexCoords;
	std::unordered_map<std::uint64_t, unsigned int> faceVertexMap;
	unsigned int faceId = 0;
};

void throwLineError(
	const std::string &filepath,
	size_t lineNumber,
	const std::string &message) {
	throw std::runtime_error(
		message + " in OBJ '" + filepath + "' at line "
		+ std::to_string(lineNumber));
}

int resolveIndex(const std::string &value, size_t count) {
	if (value.empty()) {
		return -1;
	}

	size_t parsedLength = 0;
	const int index = std::stoi(value, &parsedLength);
	if (parsedLength != value.size() || index == 0) {
		throw std::invalid_argument("OBJ indices must be complete, non-zero integers");
	}
	if (count > static_cast<size_t>(std::numeric_limits<int>::max())) {
		throw std::out_of_range("Too many OBJ attributes");
	}

	const long long resolvedIndex = index < 0
		? static_cast<long long>(count) + index
		: static_cast<long long>(index) - 1;
	if (resolvedIndex < 0 || static_cast<size_t>(resolvedIndex) >= count) {
		throw std::out_of_range("OBJ index references an unavailable attribute");
	}
	return static_cast<int>(resolvedIndex);
}

IndexPair parseFaceToken(const std::string &token, size_t positionCount, size_t texCoordCount) {
	IndexPair result;
	const size_t firstSlash = token.find('/');
	if (firstSlash == std::string::npos) {
		result.posIdx = resolveIndex(token, positionCount);
		return result;
	}

	result.posIdx = resolveIndex(token.substr(0, firstSlash), positionCount);
	const size_t secondSlash = token.find('/', firstSlash + 1);
	const std::string texCoord = secondSlash == std::string::npos
		? token.substr(firstSlash + 1)
		: token.substr(firstSlash + 1, secondSlash - firstSlash - 1);
	result.uvIdx = resolveIndex(texCoord, texCoordCount);
	return result;
}

bool parseFloat(const std::string &value, float &result) {
	std::istringstream input(value);
	return (input >> result) && input.peek() == std::char_traits<char>::eof();
}

void parsePosition(
	std::istringstream &line,
	ObjLoadState &state,
	const std::string &filepath,
	size_t lineNumber) {
	Vector3 position;
	if (!(line >> position.x >> position.y >> position.z)) {
		throwLineError(filepath, lineNumber, "Invalid vertex position");
	}
	state.positions.push_back(position);
}

void parseTexCoord(
	std::istringstream &line,
	ObjLoadState &state,
	const std::string &filepath,
	size_t lineNumber) {
	Vec2 texCoord;
	std::string component;
	if (!(line >> component) || !parseFloat(component, texCoord.u)) {
		throwLineError(filepath, lineNumber, "Invalid texture coordinate");
	}
	if (line >> component && !parseFloat(component, texCoord.v)) {
		throwLineError(filepath, lineNumber, "Invalid texture coordinate");
	}
	state.texCoords.push_back(texCoord);
}

unsigned int getOrCreateVertex(
	ObjLoadState &state,
	const IndexPair &indices,
	const std::string &filepath,
	size_t lineNumber) {
	const std::uint64_t key =
		(static_cast<std::uint64_t>(static_cast<std::uint32_t>(indices.posIdx)) << 32)
		| static_cast<std::uint32_t>(indices.uvIdx);
	const auto existingVertex = state.faceVertexMap.find(key);
	if (existingVertex != state.faceVertexMap.end()) {
		return existingVertex->second;
	}

	if (state.vertices.size()
		> static_cast<size_t>(std::numeric_limits<unsigned int>::max())) {
		throwLineError(filepath, lineNumber, "OBJ has too many vertices");
	}

	Vertex vertex{};
	vertex.position = state.positions[indices.posIdx];
	vertex.faceId = state.faceId;
	const bool hasTexCoord = indices.uvIdx >= 0;
	if (hasTexCoord) {
		vertex.texCoord = state.texCoords[indices.uvIdx];
	}

	const unsigned int vertexIndex = static_cast<unsigned int>(state.vertices.size());
	state.vertices.push_back(vertex);
	state.vertexHasTexCoords.push_back(hasTexCoord);
	state.faceVertexMap[key] = vertexIndex;
	return vertexIndex;
}

Vector3 faceNormal(const std::vector<unsigned int> &face, const ObjLoadState &state) {
	const Vector3 &origin = state.vertices[face[0]].position;
	const Vector3 &point1 = state.vertices[face[1]].position;
	const Vector3 &point2 = state.vertices[face[2]].position;
	const Vector3 normal = Vector3::cross(point1 - origin, point2 - origin);
	const float length = normal.length();
	return length > 0.0f
		? normal / length
		: Vector3(0.0f, 0.0f, 1.0f);
}

void finishFace(const std::vector<unsigned int> &face, ObjLoadState &state) {
	const Vector3 normal = faceNormal(face, state);
	for (unsigned int vertexIndex : face) {
		state.vertices[vertexIndex].normal = normal;
	}

	for (size_t i = 1; i + 1 < face.size(); ++i) {
		state.indices.push_back(face[0]);
		state.indices.push_back(face[i]);
		state.indices.push_back(face[i + 1]);
	}
	++state.faceId;
}

void parseFace(
	std::istringstream &line,
	ObjLoadState &state,
	const std::string &filepath,
	size_t lineNumber) {
	state.faceVertexMap.clear();
	std::vector<unsigned int> face;
	std::string token;
	while (line >> token) {
		IndexPair indices;
		try {
			indices = parseFaceToken(token, state.positions.size(), state.texCoords.size());
		} catch (const std::invalid_argument &error) {
			throwLineError(filepath, lineNumber, "Invalid face index: " + std::string(error.what()));
		} catch (const std::out_of_range &error) {
			throwLineError(filepath, lineNumber, "Face index out of range: " + std::string(error.what()));
		}
		if (indices.posIdx < 0) {
			throwLineError(filepath, lineNumber, "Invalid vertex index");
		}
		face.push_back(getOrCreateVertex(state, indices, filepath, lineNumber));
	}

	if (face.size() < 3) {
		throwLineError(filepath, lineNumber, "Face has fewer than three vertices");
	}
	finishFace(face, state);
}

void parseLine(
	const std::string &text,
	ObjLoadState &state,
	const std::string &filepath,
	size_t lineNumber) {
	const size_t comment = text.find('#');
	const std::string content = text.substr(0, comment);
	std::istringstream line(content);
	std::string keyword;
	if (!(line >> keyword)) {
		return;
	}

	if (keyword == "v") {
		parsePosition(line, state, filepath, lineNumber);
	} else if (keyword == "vt") {
		parseTexCoord(line, state, filepath, lineNumber);
	} else if (keyword == "f") {
		parseFace(line, state, filepath, lineNumber);
	}
}

float component(const Vector3 &value, int axis) {
	if (axis == 0) return value.x;
	if (axis == 1) return value.y;
	return value.z;
}

void generateFallbackTexCoords(ObjLoadState &state) {
	if (state.vertices.empty()
		|| std::find(state.vertexHasTexCoords.begin(), state.vertexHasTexCoords.end(), false)
			== state.vertexHasTexCoords.end()) {
		return;
	}

	Vector3 minimum = state.vertices.front().position;
	Vector3 maximum = minimum;
	for (const Vertex &vertex : state.vertices) {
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

	const float uMin = component(minimum, uAxis);
	const float vMin = component(minimum, vAxis);
	const float uExtent = extents[uAxis];
	const float vExtent = extents[vAxis];
	for (size_t i = 0; i < state.vertices.size(); ++i) {
		if (state.vertexHasTexCoords[i]) {
			continue;
		}
		state.vertices[i].texCoord.u = uExtent > 0.0f
			? (component(state.vertices[i].position, uAxis) - uMin) / uExtent
			: 0.0f;
		state.vertices[i].texCoord.v = vExtent > 0.0f
			? (component(state.vertices[i].position, vAxis) - vMin) / vExtent
			: 0.0f;
	}
}

} // namespace

Mesh::Mesh() = default;
Mesh::~Mesh() = default;

bool Mesh::loadObj(const std::string &filepath) {
	vertices_.clear();
	indecies_.clear();

	std::ifstream file(filepath);
	if (!file.is_open()) {
		throw std::runtime_error("Could not open OBJ file: " + filepath);
	}

	ObjLoadState state;
	std::string line;
	size_t lineNumber = 0;
	while (std::getline(file, line)) {
		parseLine(line, state, filepath, ++lineNumber);
	}
	if (file.bad()) {
		throw std::runtime_error("Error reading OBJ file: " + filepath);
	}

	generateFallbackTexCoords(state);
	vertices_.swap(state.vertices);
	indecies_.swap(state.indices);
	return !vertices_.empty() && !indecies_.empty();
}

const std::vector<Vertex>& Mesh::getVertices() const {
	return this->vertices_;
}

const std::vector<unsigned int>& Mesh::getIndices() const {
	return this->indecies_;
}
