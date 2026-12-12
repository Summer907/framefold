#pragma once
#include "light.hpp"

// A smaller articulated model for the hundreds of butterflies in the flock.
void miniature(V center, float size, float angle, float beat, V c) {
  Rotation rot(angle);
  for (int side = -1; side <= 1; side += 2) {
    float width = side * size * (.7f + .29f * cosf(beat) + side * .08f);
    V prev = center;
    for (int i = 0; i <= 16; i++) {
      float u = i / 16.f;
      float h = u < .5f ? 1 - u * 1.86f : .04f - (u - .5f) * 1.6f;
      float w = u < .5f ? 1.03f - .27f * u - .28f * sq(2 * u)
                        : .54f + .13f * sinf(10 * (u - .5f));
      V p = center + rot.z({width * w, -h * size, 0});
      line(center, p, c * (.15f + .47f * sq(h)));
      if (i)
        line(prev, p, c * .82f);
      prev = p;
    }
  }
}
struct Pen {
  V a, b, c, d;
  float weight;
};
constexpr Pen two[] = {
    {{-131, -123, 0}, {-115, -310, 0}, {154, -299, 0}, {121, -105, 0}, 1},
    {{121, -105, 0}, {101, 14, 0}, {-65, 117, 0}, {-143, 232, 0}, .74f},
    {{-143, 232, 0}, {-41, 216, 0}, {81, 243, 0}, {143, 223, 0}, 1.16f},
    {{143, 223, 0}, {148, 203, 0}, {152, 182, 0}, {157, 157, 0}, .42f}};
constexpr Pen seven[] = {
    {{-145, -154, 0}, {-140, -209, 0}, {-140, -238, 0}, {-134, -244, 0}, .51f},
    {{-134, -244, 0}, {-88, -234, 0}, {46, -240, 0}, {155, -240, 0}, 1.19f},
    {{155, -240, 0}, {63, -80, 0}, {-40, 59, 0}, {-64, 251, 0}, .95f}};
V glyph(int n, float f, float radius) {
  V p;
  if (n == 1) {
    float a = f * tau;
    p = {(142 + radius) * cosf(a), (253 + radius * .5f) * sinf(a), 0};
  } else {
    int i;
    if (n == 3) {
      i = f < .09f ? 0 : f < .42f ? 1 : 2;
      f = i == 0 ? f / .09f : i == 1 ? (f - .09f) / .33f : (f - .42f) / .58f;
    } else {
      i = f < .38f ? 0 : f < .71f ? 1 : f < .94f ? 2 : 3;
      f = i == 0   ? f / .38f
          : i == 1 ? (f - .38f) / .33f
          : i == 2 ? (f - .71f) / .23f
                   : (f - .94f) / .06f;
    }
    auto &a = (n == 3 ? seven : two)[i];
    p = bez(a.a, a.b, a.c, a.d, f);
    V slope = bez(a.a, a.b, a.c, a.d, f + .002f) - p;
    p += V{slope.y, -slope.x, 0} *
         (a.weight * radius / sqrtf(sq(slope.x) + sq(slope.y)));
  }
  return p + V{(n - 1.5f) * 394, 0, 0};
}

void swarm(float t) {
  RNG rng{1631};
  float hold = ease(26, 29, t);
  for (int i = 0; i < 12100; i++) {
    bool large = i < 120;
    bool wings = i < 1240;
    float k = rng(), j = rng(), u = rng(), angle = tau * rng();
    float arrival = ease(24.4f + 1.42f * k, 28.3f + .67f * j, t);
    float rise = ease(24.35f + 1.33f * k, 26.67f + .59f * j, t);
    float fly = ease(30.5f + .84f * k, 32.7f + .85f * j, t);
    float glow = ease(24.33f + 1.3f * k, 25.68f + 1.14f * k, t) *
                 (1 - ease(32.3f, 33.83f, t));
    float z = .2f + .8f * rng();
    float speed = 5 + 9 * z;
    float a = angle + 1.62f * t * (1.02f - z * .52f);
    V target = glyph(i % 4, u, 22 * rng.n());
    V p = {cosf(a) * 1120 * rise * z, sinf(a) * rise * z * 714, 0};
    float scatter = fly * (.3f + z);
    V drift = {cosf(t * speed + angle), sinf(t * speed * .56f + angle), 0};
    V dest = Rotation((1 - arrival) * 2.7f).z(target) * (1 + .027f * (t - 29));
    p = mix(p, dest, arrival) + drift * (4 + 8 * (1 - hold) + 24 * fly);
    p = p * (1 + 3.3f * scatter) +
        V{1140 * cosf(angle), 820 * sinf(angle), 0} * scatter;
    float size = wings ? 4 + 9 * sq(z) : .7f + 1.55f * sq(j);
    if (large)
      size += 61 * sq(z) * (1 - arrival);
    size *= 1 + 7 * sq(fly) * z;
    V pos = V{960, 540, 0} + p;
    V col = mix(ember, cream, z) *
            ((.28f + sq(sinf(t * 2 + angle))) * glow * (.42f + rise * .77f));
    if (wings)
      miniature(pos, size, angle * .29f - .7f + sinf(2 * t + k * 30),
                speed * t + angle, col);
    else
      spark(pos, size, col);
  }
  float solid = ease(28.22f, 29.1f, t) * (1 - ease(30.57f, 31.07f, t));
  if (solid > 0)
    for (int n = 0; n < 4; n++) {
      for (int j = -3; j <= 3; j++) {
        V last{};
        for (int i = 0; i < 420; i++) {
          V p = V{960, 540, 0} +
                glyph(n, (i + .32f) / 420, j * 4.35f) * (1 + .027f * (t - 29));
          if (i)
            line(last, p, gold * (solid * .47f));
          last = p;
        }
      }
      V p = V{960, 540, 0} +
            glyph(n, fract(.56f * t + .3f * n), 0) * (1 + .027f * (t - 29));
      star(p, 38, cream * (solid * 3), t * .26f);
    }
}
