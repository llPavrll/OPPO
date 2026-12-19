#include "menu.h"

#include <iostream>

#include "date_filter.h"
#include "sort_estates.h"

Menu::Menu(const std::vector<RealEstate>& estates) : estates_(estates) {}

void Menu::PrintEstates() const {
  for (size_t i = 0; i < estates_.size(); i++) {
    std::cout << estates_[i] << "\n";
  }
}

void Menu::PrintMenu() {
  std::cout << "\n1. Показать все\n"
            << "2. Фильтр по датам\n"
            << "3. Сортировка по цене\n"
            << "0. Выход\n"
            << "Выбор: ";
}

int Menu::ReadChoice() {
  int choice = -1;
  if (!(std::cin >> choice)) {
    if (std::cin.eof()) return 0;
    std::cin.clear();
    std::cin.ignore(1000, '\n');
    return -1;
  }
  return choice;
}

bool Menu::HandleChoice(int choice) {
  switch (choice) {
    case 1:
      PrintEstates();
      return true;
    case 2:
      RunDateFilter(estates_);
      return true;
    case 3:
      SortByCost(estates_);
      PrintEstates();
      return true;
    case 0:
      return false;
    default:
      std::cout << "Неизвестный пункт\n";
      return true;
  }
}

void Menu::Run() {
  bool running = true;
  while (running) {
    PrintMenu();
    running = HandleChoice(ReadChoice());
  }
}