/**
 * @file
 * @brief Фильтрация объектов недвижимости по диапазону дат.
 */

#ifndef DATE_FILTER_H_
#define DATE_FILTER_H_

#include <chrono>
#include <vector>

#include "real_estate.h"

/**
 * @brief Отбирает объекты, дата которых попадает в диапазон.
 *
 * Границы включаются в диапазон. Если @p from позже @p to,
 * границы меняются местами.
 *
 * @param estates Исходный список объектов.
 * @param from Одна граница диапазона.
 * @param to Другая граница диапазона.
 * @return Подходящие объекты в исходном порядке.
 */
std::vector<RealEstate> FilterByDates(const std::vector<RealEstate>& estates,
                                      std::chrono::year_month_day from,
                                      std::chrono::year_month_day to);

/**
 * @brief Запрашивает диапазон дат с консоли и выводит найденные объекты.
 *
 * Даты вводятся в формате гггг.мм.дд. При неверной дате выводится
 * сообщение, и фильтрация прекращается.
 *
 * @param estates Список объектов для поиска.
 */
void RunDateFilter(const std::vector<RealEstate>& estates);

#endif