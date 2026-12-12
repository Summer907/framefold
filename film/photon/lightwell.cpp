#include "chip.hpp"
#include "crystal.hpp"
#include "exposure.hpp"
#include "phoenix.hpp"
int main(int argc, char **argv) {
  if (argc < 3)
    return 1;
  int width = atoi(argv[1]);
  if (width < 512 || width > 7680 || width % 16)
    return 1;
  init(width);
  int first = argc > 3 ? atoi(argv[2]) : 0, end = argc > 3 ? atoi(argv[3]) : 1;
  for (int i = first; i < end; i++) {
    float t = argc > 3 ? i / 24.f : atof(argv[2]);
    bool title = t < 0 || argc > 4;
    if (t < 0)
      t = 0;
    if (title || t < 5 || t >= 36)
      chip(t, title);
    else if (t < 12)
      lattice(t);
    else if (t < 20) {
      lithography(t);
      finish();
    } else
      rise(t);
  }
}
