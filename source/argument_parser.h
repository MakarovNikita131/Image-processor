#pragma once

#include "parsed_command.h"

class ArgumentParser {
public:
    static ParsedCommand Parse(int argc, char** argv);
};