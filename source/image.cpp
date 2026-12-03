#include "image.h"
#include "exceptions.h"

Image::Image(int width_, int height_) : width(width_), height(height_) {
    if (width < 0 || height < 0) {
        throw AppException("Размеры изображения должны быть неотрицательными");
    }

    pixels.resize(height, std::vector<Pixel>(width));
}

Pixel& Image::PixelAt(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Координаты пикселя не входят в диапазон");
    }

    return pixels[y][x];
}

const Pixel& Image::PixelAt(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Координаты пикселя не входят в диапазон");
    }
    return pixels[y][x];
}