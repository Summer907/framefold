#pragma once
// Common stage units with Echo. The wafer lies in XZ, looking along -Z.
// The distances from the macro camera to silicon and from the street to a
// window differ by four orders of magnitude, so depth is reciprocal.
#include "../echo/space.hpp"
constexpr V ice{.17, .64, 1}, indigo{.085, .15, .93}, coral{1, .115, .075},
    peach{1, .45, .22}, opal{.7, .93, 1}, mint{.04, 1, .85},
    plum{.52, .038, .25}, royal{.019, .056, .345};
V cross(V a, V b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
V mirror(V p) { return {p.x, -p.y, p.z}; }
struct Stop {
  float at;
  V p;
};
template <int N> V path(const Stop (&key)[N], float now) {
  if (now <= key[0].at)
    return key[0].p;
  for (int j = 1; j < N; j++)
    if (now <= key[j].at) {
      Stop a = key[j > 1 ? j - 2 : 0], b = key[j - 1], c = key[j],
           d = key[j < N - 1 ? j + 1 : j];
      float span = c.at - b.at, k = (now - b.at) / span;
      return bez(b.p, b.p + (c.p - a.p) * (span / (3 * (c.at - a.at))),
                 c.p - (d.p - b.p) * (span / (3 * (d.at - b.at))), c.p, k);
    }
  return key[N - 1].p;
}
// Rasterize the same folded-paper silhouette used on the slides. Both
// the skyline and the wafer consult the resulting face index.
struct Facet {
  int ax, ay, bx, by, cx, cy, red, green, blue;
};
#include "facets.inc"
constexpr int texWidth = 1520, texHeight = 900;
unsigned char folds[texHeight][texWidth];
V palette[256];
void buildFolds() {
  int id = 0;
  palette[0] = {1, 1, 1};
  for (const Facet &f : facets) {
    palette[++id] =
        V{float(f.red), float(f.green), float(f.blue)} * (1.f / 255);
    for (int j = 0; j < texHeight; ++j) {
      float y = .5f * (j - texHeight / 2);
      for (int i = 0; i < texWidth; ++i) {
        float x = .5f * (i - texWidth / 2);
        auto edge = [=](int ax, int ay, int bx, int by) {
          return (x - ax) * (by - ay) - (y - ay) * (bx - ax);
        };
        float a = edge(f.ax, f.ay, f.bx, f.by),
              b = edge(f.bx, f.by, f.cx, f.cy),
              c = edge(f.cx, f.cy, f.ax, f.ay);
        if ((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0))
          folds[j][i] = id;
      }
    }
  }
}
unsigned char facetAt(float x, float z) {
  if (fabsf(x) >= texWidth * .25f || fabsf(z) >= texHeight * .25f)
    return 0;
  return folds[int(z * 2 + texHeight / 2)][int(x * 2 + texWidth / 2)];
}
V emblem(float x, float z) { return palette[facetAt(x, z)]; }
float dawn, abstract, die, imprint, glint, reflecting;
float street(float z) {
  return 23 * sinf((z - 160) * .037f) * ease(67, 150, z) + 3 * cosf(z * .04f);
}
float arcTime(float u) { return ease(43.6, 48.5, u); }
V arcPoint(float p) {
  return bez({-276, 3, 181}, {-100, 6, 54}, {72, 14, 0}, {305, 6, -123}, p);
}
V flight(float u) {
  static const Stop keys[] = {
      {14, {35, 47, 237}},    {17, {12, 42, 143}},   {19, {2, 36, 77}},
      {21, {-4, 42, 21}},     {23, {4, 56, -22}},    {25, {1, 73, -61}},
      {28, {-29, 84, -115}},  {31, {-92, 86, -139}}, {34, {-153, 103, -107}},
      {37, {-161, 127, -32}}, {40, {-84, 128, 40}},  {42, {-141, 94, 78}},
      {44, {-266, 20, 173}},  {46, {-41, 2, 91}}};
  return mix(path(keys, u), arcPoint(arcTime(u)), ease(42.7, 44.45, u));
}
V bird;
float wings;
V streetCam(float u) {
  static const Stop stops[] = {
      {5, {360, 60, 0}}, {8, {291, 29, 0}},  {11, {234, 10, 0}},
      {14, {173, 6, 0}}, {17, {112, 11, 0}}, {20, {76, 19, 0}},
      {23, {43, 12, 0}}, {26, {9, 40, 0}},   {29, {-50, 65, 0}}};
  V h = path(stops, u);
  return {street(h.x), h.y, h.x};
}
V guide(float u) {
  V p = streetCam(u + 1.25f);
  return {p.x + 4 * sinf(u * 2.36f), 2.3f + 1.05f * sinf(u * 2.79f), p.z};
}
void camera(float sec, bool title) {
  t = sec;
  label = title;
  night = title ? 0 : window(t, 3.9, 8.3, 47.4, 53.05);
  city = title ? 0 : window(t, 5.9, 9.2, 46.6, 49.75);
  dawn = title ? 0 : ease(26.4, 40.4, t);
  abstract = title ? 0 : ease(41, 46.4, t);
  die = title ? 0 : window(t, 3.5, 6.4, 51.1, 54.4);
  imprint = title ? 0 : ease(45.7, 49.1, t);
  glint = title ? sinf(t * pi * .25f) : sinf(t * 1.07f);
  bird = flight(t);
  wings = window(t, 16, 19.35, 42.3, 45.4);
  reflecting = 0;
  const float drift = title ? sinf(t * pi * .25f) : 0.f;
  float push = ease(1.25, 8.5, t), out = ease(49.25, 55.3, t);
  float dist = expf(mix(logf(10330), logf(156), push) + logf(66.f) * out);
  float tilt = .79f + .039f * drift + .58f * ease(1.1, 4.35, t) -
               1.10f * ease(4.62, 8.56, t);
  lens.tilt = mix(tilt, .98f, out);
  lens.d = dist;
  lens.focus = {-2900 * (1 - ease(.85, 4.5, t)) - 3070 * out, 0,
                266 * ease(3.6, 8, t) * (1 - out)};
  lens.angle = -.05f + .022f * drift + .39f * window(t, 1.3, 4.2, 4.4, 8.6);
  lens.roll = -.07f + .07f * ease(.9, 4, t) - .055f * out;
  lens.f = 1310;
  if (title) {
    lens.angle = -.13f + .065f * drift;
    lens.tilt = .705f + .045f * cosf(pi * t * .25f);
    lens.d = 10500;
    lens.focus = {-2820, 0, 0};
    lens.roll = -.108f;
  }
  lens.place();
  if (!title) {
    float fly = ease(6.05, 9.7, t);
    V p = streetCam(t), target = streetCam(t + 1.56f);
    target.y = mix(4, -9, window(t, 15.8, 18.9, 20.6, 22.9));
    V shine = mirror(bird);
    shine.z = fminf(shine.z, p.z - 17);
    target = mix(target, shine, window(t, 17.3, 19.3, 20, 23.92));
    static const Stop orbit[] = {
        {20, {0, 17, 76}},      {23, {2, 21, 46}},      {25, {-13, 61, 14}},
        {27, {-72, 98, -40}},   {29, {-121, 98, -85}},  {31, {-137, 112, -197}},
        {33, {-91, 122, -191}}, {35, {-61, 143, -104}}, {37, {-91, 132, 42}},
        {39, {-127, 142, 115}}, {41, {-120, 167, 170}}, {43, {-40, 231, 211}},
        {45, {19, 414, 190}},   {47, {20, 637, 53}},    {49, {0, 748, 1}},
        {50.6, {0, 903, 0}},    {53, {0, 1800, 0}}};
    float follow = ease(20.2, 24.7, t), lift = ease(41.2, 46.95, t);
    p = mix(p, path(orbit, t), follow);
    V look = bird + up * (3 + 5 * sinf(.82f * t));
    target = mix(target, look, ease(21.1, 24.9, t));
    target = mix(target, zero, lift);
    float reel = ease(49.7, 55.3, t);
    if (t >= 49) {
      p.y += 9300 * reel;
      p.x -= 3200 * reel;
      p.z += 5550 * reel;
      target.x -= 3200 * reel;
    }
    lens.f = 1310 - 156 * window(t, 17, 19, 39, 44);
    lens.pos = mix(lens.pos, p, fly);
    lens.focus = mix(lens.focus, target, fly);
    lens.fwd = unit(lens.focus - lens.pos);
    V side = unit(cross(lens.fwd, up));
    side = unit(mix(side, X, ease(44.5, 46.8, t)));
    V down = unit(cross(lens.fwd, side));
    side = unit(cross(down, lens.fwd));
    float roll = mix(lens.roll,
                     .18f * sinf(t * 1.11f) * window(t, 7, 10, 15.1, 17.5) -
                         .34f * window(t, 11.5, 13.3, 13.4, 14.9) +
                         .17f * sinf(t * .86f) * window(t, 19, 24, 39, 44) -
                         .065f * reel,
                     fly);
    lens.side = side * cosf(roll) + down * sinf(roll);
    lens.down = down * cosf(roll) - side * sinf(roll);
  }
}
