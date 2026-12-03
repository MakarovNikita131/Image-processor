#include <iostream>
#include <exception>

#include "app.h"
#include "exceptions.h"

int main(int argc, char** argv) {
    try {
        App app;
        return app.Run(argc, argv);
    } catch (const AppException& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}