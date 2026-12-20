//
// Created by Flueraru Alexandru Achille on 20/12/2026.
//

#ifndef OOP_EXCEPTIONS_H
#define OOP_EXCEPTIONS_H
#include <exception>
#include <string>

class UnknownColumnError : public std::exception {
    std::string message_;
public:
    explicit UnknownColumnError(const std::string& columnName);
    const char* what() const noexcept override;
};

class DataLoadError : public std::exception {
    std::string message_;
public:
    DataLoadError(const std::string& path, const std::string& reason);
    const char* what() const noexcept override;
};
#endif //OOP_EXCEPTIONS_H