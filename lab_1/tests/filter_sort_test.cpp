#include <gtest/gtest.h>

#include <chrono>
#include <vector>

#include "date_filter.h"
#include "real_estate.h"
#include "sort_estates.h"

namespace {

std::chrono::year_month_day Day(int year, unsigned month, unsigned day) {
  return std::chrono::year_month_day(std::chrono::year(year),
                                     std::chrono::month(month),
                                     std::chrono::day(day));
}

std::vector<RealEstate> MakeEstates() {
  std::vector<RealEstate> estates;
  estates.push_back(RealEstate("A", 2020, 5, 10, 300));
  estates.push_back(RealEstate("B", 2018, 1, 1, 100));
  estates.push_back(RealEstate("C", 2022, 12, 31, 200));
  return estates;
}

}  // namespace

TEST(SortTest, SortsByCostAscending) {
  auto estates = MakeEstates();
  SortByCost(estates);
  EXPECT_EQ(estates[0].getCost(), 100UL);
  EXPECT_EQ(estates[1].getCost(), 200UL);
  EXPECT_EQ(estates[2].getCost(), 300UL);
}

TEST(SortTest, EmptyVectorIsOk) {
  std::vector<RealEstate> estates;
  EXPECT_NO_THROW(SortByCost(estates));
  EXPECT_TRUE(estates.empty());
}

TEST(FilterTest, ReturnsOnlyInsideRange) {
  const auto found =
      FilterByDates(MakeEstates(), Day(2019, 1, 1), Day(2021, 1, 1));
  ASSERT_EQ(found.size(), 1U);
  EXPECT_EQ(found[0].getOwner(), "A");
}

TEST(FilterTest, BordersAreIncluded) {
  const auto found =
      FilterByDates(MakeEstates(), Day(2018, 1, 1), Day(2022, 12, 31));
  EXPECT_EQ(found.size(), 3U);
}

TEST(FilterTest, SwappedBordersWork) {
  const auto found =
      FilterByDates(MakeEstates(), Day(2021, 1, 1), Day(2019, 1, 1));
  EXPECT_EQ(found.size(), 1U);
}

TEST(FilterTest, NothingFoundGivesEmpty) {
  const auto found =
      FilterByDates(MakeEstates(), Day(2000, 1, 1), Day(2001, 1, 1));
  EXPECT_TRUE(found.empty());
}