#include <windows.h>

#include <iostream>
#include <string>

#include "estate_file_reader.h"
#include "menu.h"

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