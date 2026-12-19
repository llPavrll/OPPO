#include <gtest/gtest.h>

#include "errors.h"
#include "real_estate_parser.h"

TEST(ParserTest, ParsesNormalLine) {
  const RealEstateParser parser;
  const auto estate = parser.Parse("Недвижимость \"Иванов\" 2015.03.21 100");
  EXPECT_EQ(estate.getOwner(), "Иванов");
  EXPECT_EQ(estate.getCost(), 100UL);
  EXPECT_EQ(static_cast<unsigned>(estate.getDate().month()), 3U);
}

TEST(ParserTest, AnyPropertyOrder) {
  const RealEstateParser parser;
  const auto estate = parser.Parse("100 \"Иванов\" 2015.03.21");
  EXPECT_EQ(estate.getOwner(), "Иванов");
  EXPECT_EQ(estate.getCost(), 100UL);
}

TEST(ParserTest, ManySpaces) {
  const RealEstateParser parser;
  const auto estate = parser.Parse("\"Иванов\"     2015.03.21      100");
  EXPECT_EQ(estate.getCost(), 100UL);
}

TEST(ParserTest, DigitsInsideOwnerAreIgnored) {
  const RealEstateParser parser;
  const auto estate = parser.Parse("\"Иванов 7\" 2015.03.21 100");
  EXPECT_EQ(estate.getOwner(), "Иванов 7");
  EXPECT_EQ(estate.getCost(), 100UL);
}

TEST(ParserTest, LeapDayIsValid) {
  const RealEstateParser parser;
  EXPECT_NO_THROW(parser.Parse("\"Иванов\" 2020.02.29 1"));
}

TEST(ParserTest, NotLeapDayThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"Иванов\" 2019.02.29 1"), ParseError);
}

TEST(ParserTest, NoOwnerThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("Иванов 2015.03.21 100"), ParseError);
}

TEST(ParserTest, EmptyOwnerThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"\" 2015.03.21 100"), ParseError);
}

TEST(ParserTest, SpacesOwnerThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"   \" 2015.03.21 100"), ParseError);
}

TEST(ParserTest, NoDateThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"Иванов\" 100"), ParseError);
}

TEST(ParserTest, NoCostThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"Иванов\" 2015.03.21"), ParseError);
}

TEST(ParserTest, DuplicateDateThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"Иванов\" 2015.03.21 2015.03.22 100"),
               ParseError);
}

TEST(ParserTest, DuplicateCostThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"Иванов\" 2015.03.21 100 200"), ParseError);
}

TEST(ParserTest, DuplicateOwnerThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"Иванов\" \"Петров\" 2015.03.21 100"),
               ParseError);
}

TEST(ParserTest, TooLongCostThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse("\"Иванов\" 2015.03.21 1234567890"), ParseError);
}

TEST(ParserTest, EmptyLineThrows) {
  const RealEstateParser parser;
  EXPECT_THROW(parser.Parse(""), ParseError);
}