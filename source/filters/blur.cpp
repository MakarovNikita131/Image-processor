#include "blur.h"
#include "../exceptions.h"
#include <cmath>
#include <stdexcept>

namespace {

uint8_t ClampToByte(double value) {
    if (value < 0.0) {
        return 0;
    }
    if (value > 255.0) {
        return 255;
    }
    return static_cast<uint8_t>(value);
}

}  // namespace

GaussianBlurFilter::GaussianBlurFilter(double sigma)
    : sigma_(sigma) {
    if (sigma_ <= 0.0) {
        throw FilterException("Параметр размытия должен быть положительным");
    }
}

std::vector<double> GaussianBlurFilter::BuildKernel() const {
    int radius = static_cast<int>(std::ceil(3.0 * sigma_));
    int size = 2 * radius + 1;

    std::vector<double> kernel(size);
    double sum = 0.0;

    for (int i = 0; i < size; ++i) {
        int x = i - radius;
        double value = std::exp(-(x * x) / (2.0 * sigma_ * sigma_));
        kernel[i] = value;
        sum += value;
    }

    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}

void GaussianBlurFilter::Apply(Image& image) const {
    std::vector<double> kernel = BuildKernel();
    int radius = static_cast<int>(kernel.size() / 2);

    Image horizontal = image;
    Image result = image;

    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            double red = 0.0;
            double green = 0.0;
            double blue = 0.0;

            for (int k = -radius; k <= radius; ++k) {
                int nx = x + k;
                if (nx < 0) {
                    nx = 0;
                }
                if (nx >= image.width) {
                    nx = image.width - 1;
                }

                const Pixel& pixel = image.PixelAt(nx, y);
                double coeff = kernel[k + radius];

                red += coeff * pixel.r;
                green += coeff * pixel.g;
                blue += coeff * pixel.b;
            }

            Pixel& out = horizontal.PixelAt(x, y);
            out.r = ClampToByte(red);
            out.g = ClampToByte(green);
            out.b = ClampToByte(blue);
        }
    }

    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            double red = 0.0;
            double green = 0.0;
            double blue = 0.0;

            for (int k = -radius; k <= radius; ++k) {
                int ny = y + k;
                if (ny < 0) {
                    ny = 0;
                }
                if (ny >= image.height) {
                    ny = image.height - 1;
                }

                const Pixel& pixel = horizontal.PixelAt(x, ny);
                double coeff = kernel[k + radius];

                red += coeff * pixel.r;
                green += coeff * pixel.g;
                blue += coeff * pixel.b;
            }

            Pixel& out = result.PixelAt(x, y);
            out.r = ClampToByte(red);
            out.g = ClampToByte(green);
            out.b = ClampToByte(blue);
        }
    }

    image = result;
}