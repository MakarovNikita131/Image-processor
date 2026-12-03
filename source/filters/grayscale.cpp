#include "grayscale.h"

#include <cstdint>

void GrayscaleFilter::Apply(Image& image) const {
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            Pixel& pixel = image.PixelAt(x, y);

            double gray =
                0.299 * pixel.r +
                0.587 * pixel.g +
                0.114 * pixel.b;

            uint8_t value = static_cast<uint8_t>(gray);

            pixel.r = value;
            pixel.g = value;
            pixel.b = value;
        }
    }
}