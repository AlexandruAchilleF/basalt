//
// Created by Flueraru Alexandru Achille on 20/12/2026.
//
#include "Exceptions.h"

UnknownColumnError::UnknownColumnError(const std::string& columnName) : message_("Unknown column: " + columnName) {}
const char* UnknownColumnError::what() const noexcept {
    return message_.c_str();
}


DataLoadError::DataLoadError(const std::string& path, const std::string& reason) : message_("Failed to load data from " + path + ": " + reason) {}
const char* DataLoadError::what() const noexcept {
    return message_.c_str();
}