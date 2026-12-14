# BMP loader

The `BMP` class supports uncompressed 24-bit Windows BMP images with a
40-byte `BITMAPINFOHEADER` (`BI_RGB`). It does not support 32-bit images,
compressed images, or other DIB header formats.

## Image data

- The file must have the `BM` signature, one plane, and a positive width.
- Positive height means bottom-up rows; negative height means top-down rows.
  The loader normalizes both to bottom-up pixel data, suitable for OpenGL
  texture coordinates where the bottom of the image uses `v = 0`.
- BMP pixels are stored as BGR, and rows may include padding to a 4-byte
  boundary. The loader removes row padding and converts pixels to tightly
  packed RGB.

## Usage

```cpp
BMP image("resources/textures/image.bmp");
int width = image.getWidth();
int height = image.getHeight();
const unsigned char* pixels = image.getData();
```

The constructor throws `std::runtime_error` if the initial load fails.
`load(path)` returns `true` on success; on failure it returns `false`, clears
the image data, and provides a message through `getError()`.
