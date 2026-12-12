#pragma once
#include "../silk/light.hpp"
// Texture coordinates here are in world units, except for the bands of the
// giant.
constexpr V ice{.22, .55, 1}, azure{.034, .15, .61}, lilac{.37, .15, .82},
    pink{1, .07, .2}, snow{.73, .86, 1};
float clouds(float x, float y, int layers = 8, float rough = .59f) {
  float f = 0, a = 1;
  for (int o = 0; o < layers; o++) {
    f += a * (noise(x, y) - .5f);
    float t = x * 1.62f - y * 1.286f + 43.22f;
    y = y * 1.62f + x * 1.286f + 37.05f;
    x = t;
    a *= rough;
  }
  return f;
}
V galaxy(float x, float y) {
  float r = hypotf(x, y), edge = ease(1.52, .76, r);
  if (!edge)
    return {};
  float a = atan2f(y, x), z = a + 3.92f * logf(.145f + r);
  float u = r * cosf(z), v = r * sinf(z);
  float w = clouds(7 * u, 7 * v, 5);
  float n = clouds(25 * u + w, 25 * v + w, 8, .71);
  float grain = clouds(x * 253, y * 253, 4, .82);
  float soot = clouds(x * 46, y * 46, 7, .76);
  n = .77f * n + .6f * soot;
  float d = clouds(17 * u + 3, 17 * v - 2, 8, .63) +
            .61f * clouds(19 * x, 19 * y, 7, .66);
  float arms = cosf(2 * z + .86f * w + .29f * sinf(5 * z)) +
               .42f * cosf(5 * z + 9 * r + w) + .2f * sinf(8 * z + 19 * r);
  float knots = expf(2.25f * n + .94f * grain + .38f * w);
  float m = sq(sat(.46f + .43f * arms + .22f * d));
  float stripe = sinf(5 * z + 14 * r + 1.65f * w + n);
  float extinction =
      expf(-4.4f * sat(.28f + .6f * d + .24f * stripe - .37f * n) *
           ease(.03, .31, r) * ease(1.25, .71, r));
  V arm =
      mix(V{.026, .085, .8}, V{.119, .42, 1}, sat(.5f + n * .6f + w * .27f));
  V c = arm * ((.011f + .41f * m) * knots * ease(1.35, .26, r));
  c += pink * (2.3f * sq(sat(3 * (grain * .25f + d * .6f + n - .56f))) * m *
               ease(.18, .45, r));
  c += V{.51, .29, .64} * ((.043f + .028f * w) * ease(1.35, .15, r));
  c += V{1, .48, .135} *
       ((.32f + .19f * n + .095f * grain) * expf(-r * r * 10.f));
  c = c * extinction;
  c += V{1, .58, .28} * (.44f * expf(-39 * r * r) + 3.15f * expf(-252 * r * r));
  return c * edge;
}
V nebula(float x, float y) {
  float u = x + .12f * clouds(x * 3 + 5, y * 3, 5),
        v = y + .105f * clouds(x * 3, y * 3, 5);
  float n = clouds(u * 4, v * 4, 9, .65), m = clouds(x * 8 + 3, y * 8, 8, .65);
  float d = clouds(u * 14, v * 14, 7, .73);
  float band = bell((y + .52f * x + .3f * n) * 2.17f);
  V c = mix(V{.037, .105, .46}, V{.006, .36, .88}, sat(.64f * m + .46f));
  c = mix(c, V{.49, .057, .33}, sat(n * .6f + .07f + d * .4f));
  float bright = expf(1.81f * m + .82f * d - .38f * n);
  return V{.00036, .00074, .00265} +
         c * ((.0016f + .047f * band) * bright *
              (.18f + .82f * ease(-.45, .28, n + .23f * d)));
}
V bands(float x, float y) {
  float t = y + .008f * clouds(8 * x, 24 * y, 6) + .004f * sinf(x * 26 + 7 * y);
  float k = clouds(x * 14, 128 * t, 5, .65);
  float m = clouds(x * 2, 51 * t + .38f * k, 6, .66);
  float thin = clouds(24 * x, 234 * t + k, 4);
  float storm =
      sinf(y * 21.2f + .9f * m + .42f * k) + .34f * sinf(65 * t) + .74f * m;
  V c = mix(V{.04, .12, .27}, V{.56, .72, .81}, ease(-1.23, .8, storm));
  c = mix(c, V{1, .55, .24}, ease(.55, 1.7, storm + .55f * m));
  return c * (.76f + .26f * k + .16f * thin);
}
V plasma(float x, float y) {
  float stripe =
      clouds(x * 4, y * 39, 6, .72) + .7f * clouds(x * 1.1f, y * 220, 4, .65);
  float f = expf(1.53f * stripe);
  return mix(V{1, .135, .026}, V{1, .63, .26},
             ease(-1, 1.3, stripe + .3f * sinf(19 * y))) *
         f;
}
struct Atlas : Layer {
  void file(const char *name, int width, int height, V (*fill)(float, float),
            float extent, bool bake) {
    char path[2048];
    snprintf(path, sizeof(path), "%s/%s.bin",
             getenv("work") ? getenv("work") : ".cache/stars-film", name);
    init(width, height);
    FILE *fp = fopen(path, bake ? "wb" : "rb");
    if (!fp) {
      perror(path);
      exit(1);
    }
    if (bake) {
      for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
          m[j * w + i] =
              fill(extent * (2.f * i / w - 1), extent * (2.f * j / h - 1));
      if (fwrite(m, sizeof(V), w * h, fp) != size_t(w * h))
        exit(1);
    } else if (fread(m, sizeof(V), w * h, fp) != size_t(w * h))
      exit(1);
    fclose(fp);
  }
  V at(float u, float v) const {
    return sample((.5f + u * .5f) * w, (.5f + v * .5f) * h);
  }
} spiral, sky, jove, gas;
void textures(bool bake) {
  spiral.file("spiral", 2560, 2560, galaxy, 1.55, bake);
  sky.file("nebula", 2304, 2304, nebula, 1.7, bake);
  jove.file("bands", 1536, 2048, bands, 1, bake);
  gas.file("plasma", 1024, 2048, plasma, 1, bake);
}
