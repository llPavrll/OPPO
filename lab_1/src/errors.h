#ifndef ERRORS_H_
#define ERRORS_H_

#include <stdexcept>
#include <string>

class ParseError : public std::runtime_error {
 public:
  explicit ParseError(const std::string& message)
      : std::runtime_error(message) {}
};

class FileError : public std::runtime_error {
 public:
  explicit FileError(const std::string& message)
      : std::runtime_error(message) {}
};

class ValidationError : public std::runtime_error {
 public:
  explicit ValidationError(const std::string& message)
      : std::runtime_error(message) {}
};

#endif
