#pragma once

#include "matrix_filter.h"

class EdgeFilter : public MatrixFilter {
public:
    explicit EdgeFilter(double threshold);

    void Apply(Image& image) const override;

private:
    double threshold_;
};