/**
 * @file
 * @brief Чтение объектов недвижимости из файла.
 */

#ifndef ESTATE_FILE_READER_H_
#define ESTATE_FILE_READER_H_

#include <string>
#include <vector>

#include "real_estate.h"
#include "real_estate_parser.h"

/**
 * @brief Читает список объектов недвижимости из текстового файла.
 */
class EstateFileReader {
public:
  /**
   * @brief Читает файл построчно, по одному объекту в строке.
   *
   * Для неправильной строки выводит в консоль саму строку и причину
   * ошибки, после чего пропускает её.
   *
   * @param path Путь к файлу.
   * @return Успешно разобранные объекты в порядке их следования в файле.
   * @throws FileError Если файл не удалось открыть.
   */
  std::vector<RealEstate> Read(const std::string& path) const;

private:
  RealEstateParser parser_;
};

#endif