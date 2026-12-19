#include <gtest/gtest.h>

#include <fstream>
#include <string>

#include "errors.h"
#include "estate_file_reader.h"

namespace {

void WriteFile(const std::string& path, const std::string& text) {
  std::ofstream file(path);
  file << text;
}

}  // namespace

TEST(FileReaderTest, MissingFileThrows) {
  const EstateFileReader reader;
  EXPECT_THROW(reader.Read("no_such_file.txt"), FileError);
}

TEST(FileReaderTest, ReadsGoodLines) {
  WriteFile("good_test.txt",
            "\"Иванов\" 2015.03.21 100\n\"Петров\" 2016.04.22 200\n");
  const EstateFileReader reader;
  EXPECT_EQ(reader.Read("good_test.txt").size(), 2U);
}

TEST(FileReaderTest, SkipsBadLines) {
  WriteFile("mixed_test.txt",
            "\"Иванов\" 2015.03.21 100\nмусор\n\"Петров\" 2016.04.22 200\n");
  const EstateFileReader reader;
  EXPECT_EQ(reader.Read("mixed_test.txt").size(), 2U);
}

TEST(FileReaderTest, EmptyFileGivesEmptyVector) {
  WriteFile("empty_test.txt", "");
  const EstateFileReader reader;
  EXPECT_TRUE(reader.Read("empty_test.txt").empty());
}