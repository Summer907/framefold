#include "district.hpp"
#include "groove.hpp"
#include "medusa.hpp"
#include "space.hpp"
void run(float sec, bool cover) {
  conduct(sec, cover);
  floorPass();
  tonearm();
  if (!cover) {
    if (night > 0)
      district();
    if (t > 24)
      ballet();
  }
  develop();
}
int main(int argc, char **argv) {
  if (argc < 3)
    return 1;
  int w = atoi(argv[1]);
  if (w < 512 || w > 4096 || w % 16)
    return 1;
  allocate(w);
  if (strcmp(argv[2], "stills") == 0) {
    for (int i = 3; i < argc; i++) {
      float sec = atof(argv[i]);
      run(fabsf(sec), sec < 0);
    }
  } else if (argc >= 4) {
    for (int i = atoi(argv[2]); i < atoi(argv[3]); i++)
      run(i / 24.f, argc == 5);
  } else
    return 2;
}
