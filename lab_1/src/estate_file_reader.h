#ifndef ESTATE_FILE_READER_H_
#define ESTATE_FILE_READER_H_

#include <string>
#include <vector>

#include "real_estate.h"
#include "real_estate_parser.h"

class EstateFileReader {
public:
  std::vector<RealEstate> Read(const std::string& path) const;

private:
  RealEstateParser parser_;
};

#endif