#include "argument_parser.h"

#include <string>

#include "exceptions.h"

ParsedCommand ArgumentParser::Parse(int argc, char** argv) {
    if (argc == 1) {
        throw ParserException("Чтобы применить фильтры, нужно их написать");
    }

    if (argc < 3) {
        throw ParserException("Недостаточно аргументов командной строки");
    }

    ParsedCommand result;
    result.input_path = argv[1];
    result.output_path = argv[2];

    int i = 3;
    while (i < argc) {
        std::string token = argv[i];

        if (token.empty() || token[0] != '-') {
            throw ParserException("Ожидалось имя фильтра, получено: " + token);
        }

        FilterDescriptor descriptor;
        descriptor.name = token.substr(1);
        ++i;

        while (i < argc) {
            std::string arg = argv[i];

            if (!arg.empty() && arg[0] == '-') {
                break;
            }

            descriptor.args.push_back(arg);
            ++i;
        }

        result.filters.push_back(descriptor);
    }

    return result;
}