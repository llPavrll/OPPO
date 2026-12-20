/**
 * @file
 * @brief Консольное меню программы.
 */

#ifndef MENU_H_
#define MENU_H_

#include <vector>

#include "real_estate.h"

/**
 * @brief Консольное меню для работы со списком недвижимости.
 */
class Menu {
 public:
  /**
   * @brief Создаёт меню.
   * @param estates Список объектов, меню хранит его копию.
   */
  explicit Menu(const std::vector<RealEstate>& estates);
  /**
   * @brief Запускает цикл обработки команд пользователя.
   *
   * Позволяет показать все объекты, отфильтровать их по датам и
   * отсортировать по цене. Завершается при выборе пункта 0 или
   * по окончании ввода.
   */
  void Run();

 private:
  void PrintEstates() const;
  static void PrintMenu();
  static int ReadChoice();
  bool HandleChoice(int choice);

  std::vector<RealEstate> estates_;
};

#endif