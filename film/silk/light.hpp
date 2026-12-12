// A small additive renderer. Positions in shot space use a 1920 x 1080 gate.
#include "../credit.hpp"
// Keep the energy in floating point until after the diffusion pass.
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

constexpr float pi = 3.14159265f, tau = 2 * pi;
float sq(float a) { return a * a; }
float sat(float a) { return fminf(1, fmaxf(0, a)); }
float ease(float a, float b, float x) {
  float s = sat((x - a) / (b - a));
  return s * s * (3 - 2 * s);
}
float bell(float x) { return expf(-x * x); }
float mix(float x, float y, float a) { return x + (y - x) * a; }
float fract(float x) { return x - floorf(x); }
struct V {
  float x, y, z;
  V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
  V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
  V operator*(float a) const { return {x * a, y * a, z * a}; }
  V operator*(V b) const { return {x * b.x, y * b.y, z * b.z}; }
  void operator+=(V b) { *this = *this + b; }
};
V mix(V a, V b, float t) { return a + (b - a) * t; }
V bez(V a, V b, V c, V d, float t) {
  float w = 1 - t;
  return a * (w * w * w) + b * (3 * w * w * t) + c * (3 * w * t * t) +
         d * (t * t * t);
}
struct Rotation {
  float c, s;
  explicit Rotation(float t) : c(cosf(t)), s(sinf(t)) {}
  V z(V v) const { return {v.x * c - v.y * s, v.x * s + v.y * c, v.z}; }
  V x(V v) const { return {v.x, v.y * c - v.z * s, v.y * s + v.z * c}; }
  V y(V v) const { return {v.x * c + v.z * s, v.y, v.z * c - v.x * s}; }
};
struct RNG {
  uint32_t s;
  float operator()() {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return (s >> 8) * (1.f / 16777216);
  }
  float n() { return (*this)() + (*this)() + (*this)() - 1.5f; }
};
constexpr V cream{1, .72f, .38f}, gold{1, .40f, .092f}, ember{1, .125f, .036f},
    rose{.94f, .044f, .045f}, ruby{.5f, .012f, .021f}, white{1, .89f, .67f};
int W, H;
float px;
struct Layer {
  int w, h;
  V *m;
  void init(int width, int height) {
    w = width;
    h = height;
    m = (V *)calloc(w * h, sizeof(V));
  }
  V sample(float x, float y) const {
    x = fminf(w - 1.01f, fmaxf(0, x));
    y = fminf(h - 1.01f, fmaxf(0, y));
    int i = int(x), j = int(y);
    V *a = m + j * w + i;
    return mix(mix(a[0], a[1], x - i), mix(a[w], a[w + 1], x - i), y - j);
  }
  void down(const Layer &b) {
    for (int j = 0; j < h; j++)
      for (int i = 0; i < w; i++) {
        V *p = b.m + 2 * (j * b.w + i);
        m[j * w + i] = (p[0] + p[1] + p[b.w] + p[b.w + 1]) * .25f;
      }
  }
  void blend(const Layer &small, float amount) {
    for (int j = 0; j < h; j++)
      for (int i = 0; i < w; i++)
        m[j * w + i] += small.sample(i * .5f - .25f, j * .5f - .25f) * amount;
  }
} light[8], mist;
unsigned char *rgb;
void init(int width) {
  W = width;
  H = W * 9 / 16;
  px = W / 1920.f;
  rgb = (unsigned char *)malloc(W * H * 3);
  for (int i = 0; i < 8; i++)
    light[i].init(W >> i, H >> i);
  mist.init(W / 8 + 2, H / 8 + 2);
}
void dot(float x, float y, V c) {
  if (x < 0 || x >= W - 1 || y < 0 || y >= H - 1)
    return;
  int i = int(x), j = int(y);
  x -= i;
  y -= j;
  V *p = light[0].m + j * W + i;
  p[0] += c * ((1 - x) * (1 - y));
  p[1] += c * (x * (1 - y));
  p[W] += c * ((1 - x) * y);
  p[W + 1] += c * (x * y);
}
void line(V a, V b, V c) {
  a = a * px;
  b = b * px;
  if (fminf(a.x, b.x) > W || fminf(a.y, b.y) > H || fmaxf(a.x, b.x) < 0 ||
      fmaxf(a.y, b.y) < 0)
    return;
  V d = b - a;
  float len = sqrtf(d.x * d.x + d.y * d.y);
  const int n = 1 + int(len * 1.15f);
  c = c * (len * px / n);
  d = d * (1.f / n);
  for (int i = 0; i < n; i++) {
    dot(a.x, a.y, c);
    a += d;
  }
}
// Soft-focus disks with a raised rim at large circle-of-confusion radii.
void spark(V p, float radius, V c, float bokeh = 0) {
  float x = p.x * px, y = p.y * px, r = radius * px;
  if (r <= 1.15f) {
    dot(x, y, c * sq(r));
    return;
  }
  int x0 = fmaxf(0, x - r), x1 = fminf(W - 1, x + r), y0 = fmaxf(0, y - r),
      y1 = fminf(H - 1, y + r);
  float k = 1 / (r * r);
  for (int j = y0; j <= y1; j++) {
    float d = sq(y - j) * k;
    for (int i = x0; i <= x1; i++) {
      float a = 1 - d - sq(x - i) * k;
      if (a > 0)
        light[0].m[j * W + i] +=
            c * mix(a * a * a, (1.35f - .7f * a) * sat(a * 7), bokeh);
    }
  }
}
void star(V p, float r, V c, float tilt = 0) {
  spark(p, r * .19f, c * 2);
  spark(p, r * 2, c * .027f);
  for (int j = 0; j < 4; j++) {
    V ray = Rotation(tilt + j * pi * .5f).z({r, 0, 0});
    for (int i = 0; i < 12; i++)
      line(p + ray * (i / 12.f), p + ray * ((i + 1) / 12.f),
           c * (1.4f * sq(1 - i / 12.f)));
  }
}
float hash(int x, int y) {
  uint32_t n = unsigned(x) * 1015771 + unsigned(y) * 76871;
  n = (n ^ (n >> 13)) * 0x45d9f3b;
  n ^= n >> 16;
  return (n & 65535) * (1.f / 65536);
}
float noise(float x, float y) {
  int a = floorf(x), b = floorf(y);
  float u = ease(0, 1, x - a), v = ease(0, 1, y - b);
  return mix(mix(hash(a, b), hash(a + 1, b), u),
             mix(hash(a, b + 1), hash(a + 1, b + 1), u), v);
}
void atmosphere(float t, float cx, float cy, float intensity, V lightColor,
                float night) {
  for (int j = 0; j < mist.h; j++)
    for (int i = 0; i < mist.w; i++) {
      float u = i * 8.f / W, v = j * 8.f / H;
      float x = u * 8 + t * .057f, y = v * 4.5f;
      float n = noise(x * .65f, y * .65f);
      for (int k = 1; k <= 5; k++) {
        n += noise(x + n * .32f, y + n * .62f) * (.8f / (1 << k));
        float a = x * 1.66f - y * 1.25f;
        y = x * 1.25f + y * 1.66f;
        x = a;
      }
      float dist = sq((u - cx) * 2.8f) + sq((v - cy) * 1.7f);
      float g = intensity * (.12f + n * n) * expf(-dist * 2.f);
      mist.m[j * mist.w + i] =
          mix(V{.0055, .0027, .0032}, V{.002, .004, .011}, night) *
              (.45f + n * .58f) +
          lightColor * (g * .063f);
    }
}
void dust(float t, float cx, float cy, float density = 1, float drift = 0) {
  RNG rng{8817};
  for (int i = 0; i < 4500; i++) {
    float u = rng(), v = rng(), z = rng(), id = rng(), size = rng();
    float x =
        fract(u + .023f * sinf(2 * t * z + id * 71) + drift * z) * 2020 - 50;
    float y =
        fract(v - .035f * t * (.2f + z) + .015f * cosf(10 * u + t)) * 1180 - 50;
    float k = expf(-sq((x - cx) / 590) - sq((y - cy) / 475));
    float r = .5f + size * size *
                        (z > .91f ? mix(4, 31, sq((z - .91f) / .09f)) : 1.85f);
    V col = mix(ember, cream, rng()) *
            (density * (.025f + k) *
             (.06f + sq(.5f + .5f * sinf(id * 110 + t * 3))) *
             (.1f + id * id * 3) / (1 + .34f * r * r));
    spark({x, y, z}, r, col, r > 3 ? .8f : 0);
  }
}
void finish(float gain = 1, float age = 0, bool warm = true) {
  // Pyramid diffusion, with light in the highlights spilling into the shadows.
  for (int i = 1; i < 8; i++)
    light[i].down(light[i - 1]);
  for (int i = 6; i > 0; i--)
    light[i].blend(light[i + 1], .86f);
  light[0].blend(light[1], .41f);
  static unsigned char lut[65536];
  if (!lut[200])
    for (int i = 0; i < 65536; i++) {
      float l = i / 8192.f;
      lut[i] = 255.99f *
               sqrtf(l * (1.08f + l * .22f) / (1 + l * (1.035f + l * .22f)));
    }
  RNG grain{23001};
  for (int j = 0; j < H; j++) {
    V *p = light[0].m + j * W;
    for (int i = 0; i < W; i++) {
      float v = 1 - .27f * (sq((i * 2.f - W) / W) + sq((j * 2.f - H) / H));
      V c = (p[i] * gain + mist.sample(i * .125f, j * .125f)) * (8192 * v);
      float jitter = (grain() - .5f) * 16;
      auto channel = [&](float l) {
        return lut[int(fminf(65535, fmaxf(0, l + jitter)))];
      };
      unsigned char *out = rgb + 3 * (j * W + i);
      out[0] = channel(c.x);
      out[1] = channel(c.y);
      out[2] = channel(c.z);
    }
  }
  credit::draw(rgb, W, age, warm);
  fwrite(rgb, 3, W * H, stdout);
  memset(light[0].m, 0, W * H * sizeof(V));
}
