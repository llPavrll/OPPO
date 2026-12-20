/**
 * @file
 * @brief Класс объекта недвижимости.
 */

#ifndef REAL_ESTATE_H_
#define REAL_ESTATE_H_

#include <chrono>
#include <cstdint>
#include <string>

/**
 * @brief Объект недвижимости: владелец, дата и стоимость.
 */
class RealEstate {
 public:
  /**
   * @brief Создаёт объект из готовой даты.
   * @param owner Владелец.
   * @param date Дата.
   * @param cost Стоимость.
   * @throws ValidationError Если владелец пуст (или состоит только из
   * пробелов и табуляций) либо дата некорректна.
   */
  RealEstate(const std::string& owner, std::chrono::year_month_day date,
             unsigned long cost);
  /**
   * @brief Создаёт объект из года, месяца и дня.
   * @param owner Владелец.
   * @param year Год.
   * @param month Номер месяца, от 1 до 12.
   * @param day День месяца.
   * @param cost Стоимость.
   * @throws ValidationError Если владелец пуст (или состоит только из
   * пробелов и табуляций) либо дата некорректна.
   */
  RealEstate(const std::string& owner, int year, int month, int day,
             unsigned long cost);

  /**
   * @brief Возвращает владельца.
   * @return Имя владельца.
   */
  const std::string& getOwner() const { return owner_; }
  /**
   * @brief Возвращает дату.
   * @return Дата объекта.
   */
  std::chrono::year_month_day getDate() const { return date_; }
  /**
   * @brief Возвращает стоимость.
   * @return Стоимость объекта.
   */
  unsigned long getCost() const { return cost_; }

 private:
  std::string owner_;
  std::chrono::year_month_day date_;
  unsigned long cost_;
};

/**
 * @brief Выводит описание объекта в поток.
 * @param out Поток вывода.
 * @param estate Выводимый объект.
 * @return Тот же поток @p out.
 */
std::ostream& operator<<(std::ostream& out, const RealEstate& estate);

#endif
