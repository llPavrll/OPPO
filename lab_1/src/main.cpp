/**
 * @file
 * @brief Точка входа в программу.
 */

#include <windows.h>

#include <iostream>
#include <string>

#include "estate_file_reader.h"
#include "menu.h"

/**
 * @brief Загружает объекты из файла и запускает меню.
 * @param argc Количество аргументов командной строки.
 * @param argv Аргументы, argv[1] задаёт путь к файлу (по умолчанию input.txt).
 * @return 0 при успешном завершении, 1 при ошибке.
 */
int main(int argc, char* argv[]) {
  SetConsoleOutputCP(CP_UTF8);
  const std::string path = argc > 1 ? argv[1] : "input.txt";
  try {
    const EstateFileReader reader;
    Menu menu(reader.Read(path));
    menu.Run();
  } catch (const std::exception& error) {
    std::cout << "Ошибка: " << error.what() << "\n";
    return 1;
  }
  return 0;
}