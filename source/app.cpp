#include "app.h"

#include <memory>
#include <vector>

#include "argument_parser.h"
#include "bmp.h"
#include "filter.h"
#include "filter_factory.h"

int App::Run(int argc, char** argv) const {
    ParsedCommand command = ArgumentParser::Parse(argc, argv);

    Image image = BmpReader::Read(command.input_path);

    FilterFactory factory;
    std::vector<std::unique_ptr<Filter>> filters;

    for (const auto& descriptor : command.filters) {
        filters.push_back(factory.Create(descriptor));
    }

    for (const auto& filter : filters) {
        filter->Apply(image);
    }

    BmpWriter::Write(command.output_path, image);
    return 0;
}