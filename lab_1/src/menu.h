#ifndef MENU_H_
#define MENU_H_

#include <vector>

#include "real_estate.h"

class Menu {
 public:
  explicit Menu(const std::vector<RealEstate>& estates);
  void Run();

 private:
  void PrintEstates() const;
  static void PrintMenu();
  static int ReadChoice();
  bool HandleChoice(int choice);

  std::vector<RealEstate> estates_;
};

#endif