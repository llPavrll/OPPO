/**
 * @file
 * @brief Разбор строки с описанием недвижимости.
 */

#ifndef REAL_ESTATE_PARSER_H_
#define REAL_ESTATE_PARSER_H_

#include <string>

#include "real_estate.h"

/**
 * @brief Преобразует строку текста в объект RealEstate.
 */
class RealEstateParser {
 public:
  /**
   * @brief Разбирает одну строку.
   *
   * Строка должна содержать по одному разу: владельца в двойных кавычках,
   * дату в формате гггг.мм.дд и стоимость (целое число от 1 до 9 цифр).
   * Порядок свойств любой.
   *
   * @param line Разбираемая строка.
   * @return Созданный объект.
   * @throws ParseError Если свойство не найдено или указано несколько раз,
   * владелец пуст или такой даты не существует.
   */
  static RealEstate Parse(const std::string &line);
};

#endif
