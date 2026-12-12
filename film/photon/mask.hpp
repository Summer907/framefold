#pragma once
#include "../silk/light.hpp"
// Package artwork, drawn once in local XY. The levels below preserve the fine
// lines and microcontacts as the lens climbs away from the work surface.
const V coal{.041, .091, .13}, slate{.115, .197, .245}, brass{.97, .54, .19},
    foil{1, .81, .49}, nickel{.7, .81, .84}, milk{.94, .96, .945},
    teal{.03, .67, .76}, red{1, .235, .038};
constexpr int N = 2048;
struct Artwork {
  Layer m[5];
  int side;
  void rect(int x, int y, int w, int h, V col) {
    for (int j = y; j < y + h; j++)
      for (int i = x; i < x + w; i++) {
        int a = i, b = j;
        if (unsigned(i) >= N || unsigned(j) >= N)
          continue;
        if (side == 1) {
          a = N - 1 - j;
          b = i;
        } else if (side == 2) {
          a = N - 1 - i;
          b = N - 1 - j;
        } else if (side == 3) {
          a = j;
          b = N - 1 - i;
        }
        m[0].m[b * N + a] = col;
      }
  }
  void route(int x, int y, int xx, int yy, int radius, V col) {
    int n = fmaxf(abs(x - xx), abs(y - yy));
    if (!n)
      n = 1;
    for (int i = 0; i <= n; i++)
      rect(x + (xx - x) * i / n - radius, y + (yy - y) * i / n - radius,
           2 * radius + 1, 2 * radius + 1, col);
  }
  void border(int x, int y, int w, int h, int k, V c) {
    rect(x, y, w, k, c);
    rect(x, y, k, h, c);
    rect(x + w - k, y, k, h, c);
    rect(x, y + h - k, w, k, c);
  }
  void frame(int d, int k, V c) { border(d, d, N - 2 * d, N - 2 * d, k, c); }
  void contact(int x, int y, int w, int h, V c) {
    rect(x - 3, y - 3, w + 6, h + 6, coal * .64f);
    rect(x, y, w, h, foil);
    rect(x + 2, y + 3, w - 3, h - 4, c);
    rect(x + 3, y + h - 6, w - 5, 3, c * .68f);
  }
  void gate(int x, int y, int w, int h, RNG &rng) {
    V c = mix(slate, nickel, rng() * .49f);
    rect(x, y, w, h, c * .42f);
    border(x, y, w, h, 3, nickel * .85f);
    for (int j = 8; j < h - 7; j += 7) {
      V a = mix(c, brass, rng() > .91 ? .94f : .03f);
      for (int i = 7; i < w - 15; i += 19)
        rect(x + i, y + j, 16, 4, a * (.89f + .89f * rng()));
    }
  }
  void init(int layer) {
    RNG random{9237};
    for (int i = 0; i < 5; i++)
      m[i].init(N >> i, N >> i);
    side = 0;
    rect(0, 0, N, N,
         layer == 0   ? slate * .62f
         : layer == 1 ? V{.07, .21, .26}
                      : coal);
    frame(0, 7, milk);
    frame(11, 6, brass);
    frame(21, 9, slate);
    for (side = 0; side < 4; side++) {
      for (int i = 0; i < 66; i++) {
        int x = 49 + i * 30;
        int end = 491 + 16 * i;
        int start = 99 + int(random() * 72);
        int y = start + abs(x - end) * .64f;
        V c = i % 6 == 0 ? nickel : mix(brass, foil, random());
        rect(x - 11, 41, 22, 44, c * .45f);
        contact(x - 8, 46, 16, 34, c);
        route(x, 80, x, start, 2, c * .72f);
        route(x, start, end, y, 2, c * .86f);
        route(end, y, end, 487, 2, c);
        rect(end - 4, 467, 9, 14, foil);
        for (int j = 0; j < 6; j++) {
          int a = x + j * 5;
          if (random() < .4f)
            rect(a, 91, 2, 49, teal);
        }
      }
      for (int i = 0; i < 14; i++) {
        int x = 504 + i * 75;
        contact(x, 191, 58, 137, slate);
        rect(x + 2, 201, 54, 9, foil);
        rect(x + 2, 305, 54, 9, foil);
        rect(x + 8, 220, 42, 74, nickel * .46f);
        for (int j = 0; j < 3; j++)
          contact(x + 21 * j, 366, 14, 33, brass);
      }
      for (int j = 0; j < 8; j++)
        for (int i = 0; i < 8 - j; i++) {
          int x = 116 + i * 33, y = 116 + j * 33;
          rect(x, y, 20, 20, slate);
          rect(x + 3, y + 3, 14, 14, i == 0 || j == 0 ? nickel : brass);
        }
    }
    side = 0;
    if (layer == 0 || layer == 1) {
      rect(472, 472, N - 944, N - 944, coal);
      for (int j = 0; j < 6; j++)
        for (int i = 0; i < 6; i++)
          gate(493 + i * 178, 493 + j * 178, 171, 171, random);
      frame(470, 11, brass);
      frame(484, 5, milk);
    } else {
      rect(475, 475, N - 950, N - 950, slate);
      frame(470, 13, brass);
      frame(488, 6, milk);
      for (int j = 0; j < 8; j++)
        for (int i = 0; i < 8; i++) {
          int x = 509 + i * 129, y = 509 + j * 129;
          gate(x, y, 121, 121, random);
          if (i == 0 || i == 7)
            border(x + 4, y + 4, 112, 112, 3, brass);
        }
      rect(643, 643, N - 1286, N - 1286, coal * .36f);
      frame(648, 9, nickel);
      frame(665, 6, brass);
      for (int i = 0; i < 73; i++)
        rect(690 + i * 9, 683, 6, 683, mix(coal, slate, random() * .16f));
      frame(688, 3, slate);
    }
    for (int i = 1; i < 5; i++)
      m[i].down(m[i - 1]);
  }
  V lookup(float x, float y, int k) {
    return m[k].sample((1 + x) * (N >> k) * .5f, (1 + y) * (N >> k) * .5f);
  }
} art[3];
void prepare() {
  static bool ready = false;
  if (ready)
    return;
  for (int i = 0; i < 3; i++)
    art[i].init(i);
  ready = true;
}
