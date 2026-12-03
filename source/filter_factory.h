#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "filter.h"
#include "filter_descriptor.h"

class FilterFactory {
public:
    using Creator = std::function<std::unique_ptr<Filter>(const std::vector<std::string>&)>;

    FilterFactory();

    std::unique_ptr<Filter> Create(const FilterDescriptor& descriptor) const;

private:
    std::map<std::string, Creator> creators_;
};