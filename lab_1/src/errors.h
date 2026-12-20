/**
 * @file
 * @brief Классы исключений программы.
 */

#ifndef ERRORS_H_
#define ERRORS_H_

#include <stdexcept>
#include <string>

/**
 * @brief Ошибка разбора строки с описанием недвижимости.
 */
class ParseError : public std::runtime_error {
 public:
  /**
   * @brief Создаёт исключение.
   * @param message Текст ошибки.
   */
  explicit ParseError(const std::string& message)
      : std::runtime_error(message) {}
};

/**
 * @brief Ошибка работы с файлом.
 */
class FileError : public std::runtime_error {
 public:
  /**
   * @brief Создаёт исключение.
   * @param message Текст ошибки.
   */
  explicit FileError(const std::string& message)
      : std::runtime_error(message) {}
};

/**
 * @brief Недопустимые данные объекта недвижимости.
 */
class ValidationError : public std::runtime_error {
 public:
  /**
   * @brief Создаёт исключение.
   * @param message Текст ошибки.
   */
  explicit ValidationError(const std::string& message)
      : std::runtime_error(message) {}
};

#endif
