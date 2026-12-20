/**
 * @file
 * @brief Сортировка объектов недвижимости.
 */

#ifndef SORT_ESTATES_H_
#define SORT_ESTATES_H_

#include <vector>

#include "real_estate.h"

/**
 * @brief Сортирует объекты по возрастанию стоимости.
 *
 * Взаимный порядок объектов с равной стоимостью не гарантируется.
 *
 * @param[in,out] estates Сортируемый список.
 */
void SortByCost(std::vector<RealEstate>& estates);

#endif