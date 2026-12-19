#include "real_estate_parser.h"

#include <chrono>
#include <regex>
#include <string>
#include <vector>

#include "errors.h"

namespace {
const std::regex kOwner(R"re("([^"]*)")re");
const std::regex kDate(R"re((?:^|\s)(\d{4})\.(\d{2})\.(\d{2})(?=\s|$))re");
const std::regex kCost(R"re((?:^|\s)(\d{1,9})(?=\s|$))re");

std::vector<std::string> FindOnly(const std::string &text, const std::regex &re,
                                  const std::string &name) {
  std::sregex_iterator it(text.begin(), text.end(), re);
  const std::sregex_iterator end;
  if (it == end) throw ParseError("Свойство «" + name + "» не найдено");
  std::vector<std::string> groups;
  for (size_t i = 1; i < it->size(); ++i) {
    groups.push_back((*it)[i].str());
  }
  if (++it != end) {
    throw ParseError("Свойство «" + name + "» указано больше одного раза");
  }
  return groups;
}

bool IsValidDate(int year, int month, int day) {
  return std::chrono::year_month_day(
             std::chrono::year(year),
             std::chrono::month(static_cast<unsigned>(month)),
             std::chrono::day(static_cast<unsigned>(day)))
      .ok();
}

void CheckOwner(const std::string &owner) {
  if (owner.find_first_not_of(" \t") == std::string::npos) {
    throw ParseError("Владелец не может быть пустым");
  }
}

RealEstate MakeEstate(const std::vector<std::string> &owner,
                      const std::vector<std::string> &date,
                      const std::vector<std::string> &cost) {
  const int year = std::stoi(date[0]);
  const int month = std::stoi(date[1]);
  const int day = std::stoi(date[2]);
  CheckOwner(owner[0]);
  if (!IsValidDate(year, month, day)) {
    throw ParseError("Такой даты не существует: " + date[0] + "." + date[1] +
                     "." + date[2]);
  }
  return RealEstate(owner[0], year, month, day, std::stoul(cost[0]));
}
}  // namespace

RealEstate RealEstateParser::Parse(const std::string &line) {
  const auto owner = FindOnly(line, kOwner, "владелец");
  const std::string rest = std::regex_replace(line, kOwner, " ");
  const auto date = FindOnly(rest, kDate, "дата");
  const auto cost = FindOnly(rest, kCost, "стоимость");
  return MakeEstate(owner, date, cost);
}