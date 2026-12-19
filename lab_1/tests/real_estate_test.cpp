#include <gtest/gtest.h>

#include "errors.h"
#include "real_estate.h"

TEST(RealEstateTest, CreatesValidObject) {
  const RealEstate estate("Иванов", 2020, 2, 29, 100);
  EXPECT_EQ(estate.getOwner(), "Иванов");
  EXPECT_EQ(estate.getCost(), 100UL);
  EXPECT_EQ(static_cast<int>(estate.getDate().year()), 2020);
}

TEST(RealEstateTest, EmptyOwnerThrows) {
  EXPECT_THROW(RealEstate("", 2020, 1, 1, 100), ValidationError);
}

TEST(RealEstateTest, SpacesOwnerThrows) {
  EXPECT_THROW(RealEstate("   ", 2020, 1, 1, 100), ValidationError);
}

TEST(RealEstateTest, WrongMonthThrows) {
  EXPECT_THROW(RealEstate("Иванов", 2020, 13, 1, 100), ValidationError);
}

TEST(RealEstateTest, WrongDayThrows) {
  EXPECT_THROW(RealEstate("Иванов", 2019, 2, 29, 100), ValidationError);
}