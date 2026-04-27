#pragma once
#include <stdexcept>
#include <string>

class FormatException : public std::invalid_argument {
public:
    FormatException(const std::string& msg) : std::invalid_argument(msg) {}
};

class MathException {
private:
    std::string message;
public:
    MathException(const std::string& msg) : message(msg) {}
    std::string what() const { return message; }
};