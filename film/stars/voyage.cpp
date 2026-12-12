#include "atlas.hpp"
constexpr V center{960, 540, 0};
void flare(V p, float r, V c, float angle = 0) {
  spark(p, r * .078f, c * 6);
  spark(p, r * .27f, c * .51f);
  spark(p, r * 1.06f, c * .048f);
  for (int i = 0; i < 6; i++) {
    V d =
        Rotation(angle + i * pi / 3).z({r * (i % 3 == 0 ? 1.27f : .78f), 0, 0});
    for (int j = 0; j < 12; j++)
      line(p + d * (j / 12.f), p + d * ((j + 1) / 12.f),
           c * (1.74f * sq(1 - j / 12.f)));
  }
}
V stellar(float q) {
  return q < .68f ? mix(ice, snow, q * 1.47f)
                  : mix(white, V{1, .36, .16}, (q - .68f) * 3.1f);
}
void background(float t, float shift, float angle, float zoom, float gain,
                bool title = false) {
  Rotation inv(-angle), rot(angle);
  for (int j = 0; j < H; j++) {
    V p = inv.z({-960, j / px - 540, 0}) * (.00063f / zoom);
    V dir = inv.z({.00063f / (px * zoom), 0, 0});
    for (int i = 0; i < W; i++, p += dir) {
      float mask = title ? .14f + .86f * ease(50, 1040, i / px) : 1;
      light[0].m[j * W + i] =
          sky.at(p.x + shift, p.y) * V{.79, .69, 1} * (gain * mask);
    }
  }
  RNG rng{36974};
  for (int i = 0; i < 22800; i++) {
    V p = {rng() * 3840 - 1920, rng() * 3560 - 1780, 0};
    float id = rng(), seed = rng(), q = rng(), depth = rng();
    p = rot.z({p.x - shift * (1400 + depth * 470), p.y, 0}) * zoom + center;
    if (p.x < -100 || p.x > 2020 || p.y < -100 || p.y > 1180)
      continue;
    float flicker =
        .86f + .22f * sinf(seed * 181 + t * 2) + .13f * sinf(5 * t + q * 50);
    float a = flicker * (.012f + 1.9f * sq(sq(sq(id)))) *
              (title ? .045f + .955f * ease(470, 1020, p.x) : 1);
    V c = stellar(q) * (gain * a);
    if (id > .994f)
      flare(p, 9 + 34 * sq(seed), c * (.54f + depth), 1.57f);
    else
      spark(p, .64f + sq(seed) * 1.55f, c * (.13f + .92f * depth));
  }
}
void island(float t, bool title) {
  float phase = t * tau / 8;
  float p = title ? 1 : ease(27.6f, 37.75f, t);
  float travel = 1 - p;
  float s = title ? 1 + .023f * sinf(phase)
                  : 1 + travel * travel * 10.8f + .025f * (40 - t);
  float track = title ? .021f * sinf(phase) : .033f * (40 - t);
  float roll = -.57f + track - 1.67f * travel;
  float tilt = 1.075f - .91f * travel + track * .3f;
  float spin = .2f - track * .72f - .94f * travel;
  float radius = 827 * s;
  V origin = {1342 - 382 * travel, 517 + 23 * travel, 0};
  V offset = V{.45f, -.27f, 0} * travel;
  Rotation rx(tilt), rz(roll), ry(spin), unroll(-roll), unspin(-spin);
  background(title ? phase : t, .02f + track, -track * .5f, 1 + .32f * travel,
             .63f, true);
  // Perspective projection onto a tilted dust disk, then a distinct stellar
  // halo.
  for (int j = 0; j < H; j++) {
    V d = unroll.z({-origin.x, j / px - origin.y, 0}) * (1 / radius);
    V step = unroll.z({1 / (px * radius), 0, 0});
    for (int i = 0; i < W; i++, d += step) {
      float den = rx.c + .19f * d.y * rx.s;
      if (den < .12f)
        continue;
      V q = unspin.z({d.x * rx.c / den, d.y / den, 0}) + offset;
      if (fabsf(q.x) > 1.55f || fabsf(q.y) > 1.55f)
        continue;
      V c = spiral.at(q.x / 1.55f, q.y / 1.55f);
      light[0].m[j * W + i] +=
          c * (.16f + .84f * ease(420, 990, i / px + travel * 900));
    }
  }
  auto project = [&](V pos) {
    V v = rz.z(rx.x(ry.z(pos - offset)));
    return origin + v * (radius / (1 - .19f * v.z));
  };
  RNG rng{425019};
  for (int i = 0; i < 585000; i++) {
    float a = rng() * tau, r = 1.48f * rng(), z = rng.n(), q = rng(), m = rng(),
          id = rng();
    if (i % 3 == 0)
      a = i % 2 * pi - 3.92f * logf(.145f + r) + rng.n() * .32f;
    V v = {r * cosf(a), r * sinf(a), z * (.027f + .135f * sq(m))};
    V p = project(v);
    if (p.x < -15 || p.x > 1935 || p.y < -15 || p.y > 1095)
      continue;
    float mask = ease(1.48, .48, r) * ease(.003, .12, r) *
                 ease(380, 950, p.x + travel * 900);
    V tile = spiral.at(v.x / 1.55f, v.y / 1.55f);
    V c = stellar(q) * (mask * (.011f + .42f * tile.z + .035f * m) *
                        (.15f + 3.4f * sq(sq(id))) *
                        (.79f + .23f * cosf(m * 109 + phase * 4)));
    float size = (.54f + .88f * sq(id)) * sqrtf(s);
    if (m > .99925f)
      flare(p, 14 * size, c * 4.2f, 1.57f);
    else
      spark(p, size, c);
  }
  V sun = project({});
  spark(sun, 391 * sqrtf(s), V{1, .52, .21} * .42f);
  spark(sun, 111 * sqrtf(s), white * 3);
}
#include "gravity.hpp"
#include "orbit.hpp"
int main(int argc, char **argv) {
  if (argc == 1) {
    textures(true);
    return 0;
  }
  int width = atoi(argv[1]);
  if (argc < 3 || width < 512 || width > 7680 || width % 16)
    return 1;
  textures(false);
  init(width);
  int from = argc > 3 ? atoi(argv[2]) : 0, end = argc > 3 ? atoi(argv[3]) : 1;
  for (int i = from; i < end; i++) {
    float t = argc > 3 ? i / 24.f : atof(argv[2]);
    bool title = t < 0 || argc > 4;
    if (t < 0)
      t = 0;
    if (title || t >= 28)
      island(t, title);
    else if (t < 16)
      sunrise(t);
    else if (t < 25.5f)
      horizon(t);
    if (t > 23.7f && t < 31.7f)
      crossing(t);
    finish(1, t - 36.64f, false);
  }
}
