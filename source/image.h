#pragma once

#include <vector>
#include <stdexcept>
#include "pixel.h"

class Image {
public:
    int width = 0;
    int height = 0;
    std::vector<std::vector<Pixel>> pixels;

    Image() = default;
    Image(int width_, int height_);

    Pixel& PixelAt(int x, int y);
    const Pixel& PixelAt(int x, int y) const;
};