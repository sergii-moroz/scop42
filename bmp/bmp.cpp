#include <fstream>
#include <limits>
#include <stdexcept>
#include <vector>

#include "bmp.hpp"

struct BMPFileHeader {
	std::uint16_t type;
	std::uint32_t pixelDataOffset;
};

struct DIBHeader {
	std::uint32_t size;
	std::int32_t width;
	std::int32_t height;
	std::uint16_t planes;
	std::uint16_t bitsPerPixel;
	std::uint32_t compression;
};

std::uint16_t readU16(std::istream& file) {
	unsigned char bytes[2];
	file.read(reinterpret_cast<char*>(bytes), sizeof(bytes));
	if (!file) {
		throw std::runtime_error("Unexpected end of file while reading a 16-bit value");
	}

	return static_cast<std::uint16_t>(bytes[0]) |
		(static_cast<std::uint16_t>(bytes[1]) << 8);
}

std::uint32_t readU32(std::istream& file) {
	unsigned char bytes[4];
	file.read(reinterpret_cast<char*>(bytes), sizeof(bytes));
	if (!file) {
		throw std::runtime_error("Unexpected end of file while reading a 32-bit value");
	}

	return static_cast<std::uint32_t>(bytes[0]) |
		(static_cast<std::uint32_t>(bytes[1]) << 8) |
		(static_cast<std::uint32_t>(bytes[2]) << 16) |
		(static_cast<std::uint32_t>(bytes[3]) << 24);
}

std::int32_t readI32(std::istream& file) {
	const std::uint32_t value = readU32(file);
	const std::uint32_t signedMax =
		static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max());
	if (value <= signedMax) {
		return static_cast<std::int32_t>(value);
	}

	return -1 - static_cast<std::int32_t>(
		std::numeric_limits<std::uint32_t>::max() - value);
}

BMPFileHeader readBMPFileHeader(std::istream& file) {
	BMPFileHeader header;
	header.type = readU16(file);
	readU32(file); // File size
	readU16(file); // Reserved
	readU16(file); // Reserved
	header.pixelDataOffset = readU32(file);

	if (header.type != 0x4D42) {
		throw std::runtime_error("File does not have a BMP signature");
	}

	return header;
}

DIBHeader readDIBHeader(std::istream& file) {
	DIBHeader header;
	header.size = readU32(file);
	if (header.size != 40) {
		throw std::runtime_error("Only 40-byte BITMAPINFOHEADER files are supported");
	}

	header.width = readI32(file);
	header.height = readI32(file);
	header.planes = readU16(file);
	header.bitsPerPixel = readU16(file);
	header.compression = readU32(file);
	readU32(file); // Image size
	readI32(file); // Horizontal resolution
	readI32(file); // Vertical resolution
	readU32(file); // Colors used
	readU32(file); // Important colors

	return header;
}

void validateHeaders(const BMPFileHeader& bmpHeader, const DIBHeader& dibHeader) {
	if (bmpHeader.pixelDataOffset < 54) {
		throw std::runtime_error("BMP pixel data offset overlaps its headers");
	}
	if (dibHeader.planes != 1) {
		throw std::runtime_error("BMP must have exactly one color plane");
	}
	if (dibHeader.bitsPerPixel != 24) {
		throw std::runtime_error("Only 24-bit BMP images are supported");
	}
	if (dibHeader.compression != 0) {
		throw std::runtime_error("Compressed BMP images are not supported");
	}
	if (dibHeader.width <= 0 || dibHeader.height == 0) {
		throw std::runtime_error("BMP dimensions must be non-zero and width must be positive");
	}
	if (dibHeader.height == std::numeric_limits<std::int32_t>::min()) {
		throw std::runtime_error("BMP height is too large");
	}
}

std::vector<unsigned char> readPixelData(
	std::ifstream& file,
	const BMPFileHeader& bmpHeader,
	const DIBHeader& dibHeader,
	int width,
	int height) {
	const std::uint64_t bytesPerPixel = 3;
	const std::uint64_t unpaddedRowSize = static_cast<std::uint64_t>(width) * bytesPerPixel;
	const std::uint64_t rowSize = ((unpaddedRowSize + 3) / 4) * 4;
	const std::uint64_t dataSize = unpaddedRowSize * static_cast<std::uint64_t>(height);

	if (rowSize > static_cast<std::uint64_t>(std::numeric_limits<std::streamsize>::max()) ||
		dataSize > static_cast<std::uint64_t>(std::numeric_limits<std::size_t>::max())) {
		throw std::runtime_error("BMP dimensions are too large");
	}

	std::vector<unsigned char> pixels;
	if (dataSize > pixels.max_size()) {
		throw std::runtime_error("BMP image is too large to fit in memory");
	}
	pixels.resize(static_cast<std::size_t>(dataSize));
	std::vector<unsigned char> row(static_cast<std::size_t>(rowSize));

	file.seekg(static_cast<std::streamoff>(bmpHeader.pixelDataOffset), std::ios::beg);
	if (!file) {
		throw std::runtime_error("Could not seek to BMP pixel data");
	}

	for (int y = 0; y < height; ++y) {
		file.read(reinterpret_cast<char*>(row.data()), static_cast<std::streamsize>(rowSize));
		if (!file) {
			throw std::runtime_error("Unexpected end of file while reading BMP pixel data");
		}

		const int destinationY = dibHeader.height > 0 ? y : height - 1 - y;
		const std::size_t destinationRow = static_cast<std::size_t>(destinationY) *
			static_cast<std::size_t>(width) * static_cast<std::size_t>(bytesPerPixel);

		for (int x = 0; x < width; ++x) {
			const std::size_t sourceIndex = static_cast<std::size_t>(x) * static_cast<std::size_t>(bytesPerPixel);
			const std::size_t destinationIndex = destinationRow + sourceIndex;
			pixels[destinationIndex] = row[sourceIndex + 2];
			pixels[destinationIndex + 1] = row[sourceIndex + 1];
			pixels[destinationIndex + 2] = row[sourceIndex];
		}
	}

	return pixels;
}

BMP::BMP(const char* filename) : width(0), height(0) {
	if (filename == nullptr) {
		throw std::invalid_argument("BMP filename must not be null");
	}
	if (!load(filename)) {
		throw std::runtime_error(error);
	}
}

BMP::~BMP() = default;

bool BMP::load(const std::string& filename) {
	clear();
	error.clear();

	try {
		std::ifstream file(filename.c_str(), std::ios::binary);
		if (!file) {
			throw std::runtime_error("Could not open file");
		}

		const BMPFileHeader bmpHeader = readBMPFileHeader(file);
		const DIBHeader dibHeader = readDIBHeader(file);
		validateHeaders(bmpHeader, dibHeader);

		const int loadedWidth = dibHeader.width;
		const int loadedHeight = dibHeader.height < 0 ? -dibHeader.height : dibHeader.height;
		std::vector<unsigned char> loadedData =
			readPixelData(file, bmpHeader, dibHeader, loadedWidth, loadedHeight);

		width = loadedWidth;
		height = loadedHeight;
		data.swap(loadedData);
		return true;
	} catch (const std::runtime_error& exception) {
		clear();
		error = "Failed to load BMP '" + filename + "': " + exception.what();
		return false;
	}
}

void BMP::clear() {
	width = 0;
	height = 0;
	std::vector<unsigned char>().swap(data);
}

int BMP::getWidth() const {
	return width;
}

int BMP::getHeight() const {
	return height;
}

const unsigned char* BMP::getData() const {
	return data.empty() ? nullptr : data.data();
}

const std::string& BMP::getError() const {
	return error;
}
