#include "matrix_filter.h"

#include <algorithm>

MatrixFilter::MatrixFilter(const std::vector<std::vector<double>>& kernel)
    : kernel_(kernel) {
}

void MatrixFilter::Apply(Image& image) const {
    Image source = image;

    int kernel_size = static_cast<int>(kernel_.size());
    int radius = kernel_size / 2;

    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            double red = 0.0;
            double green = 0.0;
            double blue = 0.0;

            for (int ky = 0; ky < kernel_size; ++ky) {
                for (int kx = 0; kx < kernel_size; ++kx) {
                    int nx = x + kx - radius;
                    int ny = y + ky - radius;

                    nx = std::max(0, std::min(nx, image.width - 1));
                    ny = std::max(0, std::min(ny, image.height - 1));

                    const Pixel& pixel = source.PixelAt(nx, ny);
                    double coeff = kernel_[ky][kx];

                    red += coeff * pixel.r;
                    green += coeff * pixel.g;
                    blue += coeff * pixel.b;
                }
            }

            Pixel& out = image.PixelAt(x, y);

            out.r = static_cast<uint8_t>(std::max(0.0, std::min(red, 255.0)));
            out.g = static_cast<uint8_t>(std::max(0.0, std::min(green, 255.0)));
            out.b = static_cast<uint8_t>(std::max(0.0, std::min(blue, 255.0)));
        }
    }
}