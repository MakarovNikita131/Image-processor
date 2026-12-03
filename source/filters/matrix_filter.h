#pragma once

#include "../filter.h"
#include <vector>

class MatrixFilter : public Filter {
public:
    explicit MatrixFilter(const std::vector<std::vector<double>>& kernel);

    void Apply(Image& image) const override;

protected:
    std::vector<std::vector<double>> kernel_;
};