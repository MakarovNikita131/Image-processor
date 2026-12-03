#include "circular_wrap.h"

#include <cmath>

#include "../exceptions.h"

namespace {

int Clamp(int value, int min_val, int max_val) {
    if (value < min_val) {
        return min_val;
    }
    if (value > max_val) {
        return max_val;
    }
    return value;
}

}  // namespace

CircularWrapFilter::CircularWrapFilter(int radius, double angle) : radius_(radius), angle_(angle) {
    if (radius_ <= 0) {
        throw FilterException("Радиус должен быть положительным");
    }
}

void CircularWrapFilter::Apply(Image& image) const {
    Image source = image;
    int center_x = image.width / 2;
    int center_y = image.height / 2;

    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            int dx = x - center_x;
            int dy = y - center_y;

            double dist = std::sqrt(dx * dx + dy * dy);

            if (dist > radius_) {
                continue;
            }

            double current_angle = std::atan2(dy, dx);
            double new_angle = current_angle + angle_ * (radius_ - dist) / radius_;

            int new_x = static_cast<int>(center_x + dist * std::cos(new_angle));
            int new_y = static_cast<int>(center_y + dist * std::sin(new_angle));

            new_x = Clamp(new_x, 0, image.width - 1);
            new_y = Clamp(new_y, 0, image.height - 1);

            image.PixelAt(x, y) = source.PixelAt(new_x, new_y);
        }
    }
}