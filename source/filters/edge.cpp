#include "edge.h"

EdgeFilter::EdgeFilter(double threshold)
    : MatrixFilter({
        { 0, -1,  0},
        {-1,  4, -1},
        { 0, -1,  0}
    }),
      threshold_(threshold) {
}

void EdgeFilter::Apply(Image& image) const {
    MatrixFilter::Apply(image);

    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            Pixel& pixel = image.PixelAt(x, y);
            uint8_t value = pixel.r;

            if (value > threshold_ * 255) {
                pixel.r = 255;
                pixel.g = 255;
                pixel.b = 255;
            } else {
                pixel.r = 0;
                pixel.g = 0;
                pixel.b = 0;
            }
        }
    }
}