#include "estate_file_reader.h"

#include <fstream>
#include <iostream>

#include "errors.h"

std::vector<RealEstate> EstateFileReader::Read(const std::string& path) const {
  std::ifstream file(path);
  if (!file.is_open()) throw FileError("Файл не найден: " + path);
  std::vector<RealEstate> estates;
  std::string line;
  while (std::getline(file, line)) {
    try {
      estates.push_back(parser_.Parse(line));
    } catch (const ParseError& error) {
      std::cout << "Неправильная строка: " << line << "\n"
                << "Причина: " << error.what() << "\n\n";
    }
  }
  return estates;
}