#include "game_files.h"
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::string error;
  auto path = oratan::LocateGameFiles(argv[1], &error);
  if (path.empty()) {
    std::cerr << error << '\n';
    return 1;
  }
  std::cout << path << '\n';
  return 0;
}
