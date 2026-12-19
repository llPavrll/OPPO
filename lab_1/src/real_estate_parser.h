#ifndef REAL_ESTATE_PARSER_H_
#define REAL_ESTATE_PARSER_H_

#include <string>

#include "real_estate.h"

class RealEstateParser {
 public:
  static RealEstate Parse(const std::string &line);
};

#endif
