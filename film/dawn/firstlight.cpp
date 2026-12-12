#include "city.hpp"
#include "optics.hpp"
#include "phoenix.hpp"
void frame(float at, bool loop) {
  camera(at, loop);
  if (night < 1 || imprint > 0)
    bench();
  else
    memset(light[0].m, 0, W * H * sizeof(V));
  if (night > 0)
    firmament();
  if (city > 0) {
    if (t > 8.1f && t < 27) {
      reflecting = 1;
      reflectScene();
      buildings();
      gantry();
      guideLight();
      firebird();
      reflectScene();
      reflecting = 0;
    }
    polish();
    outskirts();
    paths();
    buildings();
    gantry();
    guideLight();
    firebird();
    wake();
    pollen();
  }

  develop();
}
int main(int argc, char **argv) {
  if (argc < 4)
    return 1;
  int w = atoi(argv[1]);
  if (w < 512 || w > 4096 || w % 16)
    return 2;
  allocate(w);
  spectrum();
  buildFolds();
  if (!strcmp(argv[2], "stills")) {
    for (int i = 3; i < argc; i++) {
      float s = atof(argv[i]);
      frame(fabsf(s), s < 0);
    }
  } else if (argc >= 4)
    for (int f = atoi(argv[2]); f < atoi(argv[3]); f++)
      frame(f / 24.f, argc > 4);
}
