#ifndef BMP_HPP
#define BMP_HPP

#include <cstdint>
#include <string>
#include <vector>

class BMP {
public:
		explicit BMP(const char* filename);
		~BMP();

		bool load(const std::string& filename);

		int getWidth() const;
		int getHeight() const;
		const unsigned char* getData() const;
		const std::string& getError() const;

private:
		void clear();

		std::int32_t width;
		std::int32_t height;

		std::vector<unsigned char> data;
		std::string error;
};

#endif
