#pragma once

#include "../filter.h"

class CircularWrapFilter : public Filter {
public:
    CircularWrapFilter(int radius, double angle);

    void Apply(Image& image) const override;

private:
    int radius_;
    double angle_;
};