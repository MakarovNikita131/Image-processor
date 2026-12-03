#include "filter_factory.h"

#include "exceptions.h"
#include "filters/blur.h"
#include "filters/crop.h"
#include "filters/edge.h"
#include "filters/grayscale.h"
#include "filters/negative.h"
#include "filters/sharpening.h"
#include "filters/circular_wrap.h"

namespace {

int ParseInt(const std::string& s) {
    size_t pos = 0;
    int value = 0;

    try {
        value = std::stoi(s, &pos);
    } catch (...) {
        throw FilterException("Недопустимое целое число: " + s);
    }

    if (pos != s.size()) {
        throw FilterException("Недопустимое целое число: " + s);
    }

    return value;
}

double ParseDouble(const std::string& s) {
    size_t pos = 0;
    double value = 0.0;

    try {
        value = std::stod(s, &pos);
    } catch (...) {
        throw FilterException("Недопустимое нецелое число: " + s);
    }

    if (pos != s.size()) {
        throw FilterException("Недопустимое нецелое число: " + s);
    }

    return value;
}

}  // namespace

FilterFactory::FilterFactory() {
    creators_["crop"] = [](const std::vector<std::string>& args) -> std::unique_ptr<Filter> {
        if (args.size() != 2) {
            throw FilterException("Фильтр crop ожидает 2 аргумента");
        }

        int width = ParseInt(args[0]);
        int height = ParseInt(args[1]);

        if (width <= 0 || height <= 0) {
            throw FilterException("Значение кропа должно быть положительным");
        }

        return std::make_unique<CropFilter>(width, height);
    };

    creators_["gs"] = [](const std::vector<std::string>& args) -> std::unique_ptr<Filter> {
        if (!args.empty()) {
            throw FilterException("Фильтр graysacle не ожидает аргументы");
        }

        return std::make_unique<GrayscaleFilter>();
    };

    creators_["neg"] = [](const std::vector<std::string>& args) -> std::unique_ptr<Filter> {
        if (!args.empty()) {
            throw FilterException("Фильтр negative не ожидает аргументы");
        }

        return std::make_unique<NegativeFilter>();
    };

    creators_["sharp"] = [](const std::vector<std::string>& args) -> std::unique_ptr<Filter> {
        if (!args.empty()) {
            throw FilterException("Фильтр sharp не ожидает аргументы");
        }

        return std::make_unique<SharpeningFilter>();
    };

    creators_["edge"] = [](const std::vector<std::string>& args) -> std::unique_ptr<Filter> {
        if (args.size() != 1) {
            throw FilterException("Фильтр edge ожидает 1 аргумент");
        }

        double threshold = ParseDouble(args[0]);

        if (threshold < 0.0 || threshold > 1.0) {
            throw FilterException("Порог фильтра Edge должен быть в диапазоне [0, 1]");
        }

        return std::make_unique<EdgeFilter>(threshold);
    };

    creators_["blur"] = [](const std::vector<std::string>& args) -> std::unique_ptr<Filter> {
        if (args.size() != 1) {
            throw FilterException("Фильтр blur ожидает 1 аргумент");
        }

        double sigma = ParseDouble(args[0]);

        if (sigma <= 0.0) {
            throw FilterException("Значение размытия должно быть положительным");
        }

        return std::make_unique<GaussianBlurFilter>(sigma);
    };

    creators_["cwrap"] = [](const std::vector<std::string>& args) -> std::unique_ptr<Filter> {
    if (args.size() != 2) {
        throw FilterException("Фильтр circular_wrap ожидает 2 аргумента: radius angle");
    }

    int radius = ParseInt(args[0]);
    double angle = ParseDouble(args[1]);

    if (radius <= 0) {
        throw FilterException("Радиус должен быть положительным");
    }

    return std::make_unique<CircularWrapFilter>(radius, angle);
    };
}

std::unique_ptr<Filter> FilterFactory::Create(const FilterDescriptor& descriptor) const {
    auto it = creators_.find(descriptor.name);
    if (it == creators_.end()) {
        throw FilterException("Неизвестный фильтр: " + descriptor.name);
    }

    return it->second(descriptor.args);
}