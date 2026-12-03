#pragma once

#include <stdexcept>

class AppException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class FileException : public AppException {
public:
    using AppException::AppException;
};

class BmpException : public AppException {
public:
    using AppException::AppException;
};

class ParserException : public AppException {
public:
    using AppException::AppException;
};

class FilterException : public AppException {
public:
    using AppException::AppException;
};