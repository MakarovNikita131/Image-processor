#pragma once

#include <string>
#include <vector>
#include "filter_descriptor.h"

struct ParsedCommand {
    std::string input_path;
    std::string output_path;
    std::vector<FilterDescriptor> filters;
};