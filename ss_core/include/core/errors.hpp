#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

namespace ss::core {

class Error : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class AddressError : public Error {
public:
    using Error::Error;
};

class ParseError : public Error {
public:
    ParseError(const std::string& message, std::size_t position)
        : Error("ошибка в формуле, позиция " + std::to_string(position + 1) + ": " + message),
          position_(position) {}

    std::size_t position() const noexcept {
        return position_;
    }

private:
    std::size_t position_;
};

class FileFormatError : public Error {
public:
    explicit FileFormatError(const std::string& message) : Error(message), line_(0) {}

    FileFormatError(const std::string& message, std::size_t line)
        : Error("строка " + std::to_string(line) + ": " + message), line_(line) {}

    std::size_t line() const noexcept {
        return line_;
    }

private:
    std::size_t line_;
};

class LimitError : public Error {
public:
    using Error::Error;
};

}
