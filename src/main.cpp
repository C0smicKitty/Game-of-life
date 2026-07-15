#include "../include/Window.h"
#include <string>

int main(int argc, char *argv[]) {

  int seed = 0;
  if (argc > 1) {
    seed = std::stoi(argv[1]);
  };

  Conway conway(1920, 1080, 32);
  conway.SetSeed(seed);
  conway.Run();
  conway.Exit();

  return 0;
}
