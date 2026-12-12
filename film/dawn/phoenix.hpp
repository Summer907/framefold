#pragma once
#include "stage.hpp"
// The surface is made of luminous rachises, barbs and fine pennant ribbons.
// Local frame follows the path tangent. The mirror pass uses the identical
// pose and feather generator with an inverted camera.
struct Firebird {
  V left, vertical, front, base;
  float phase, size, strength, heat;
  V vec(V a) const {
    return (left * a.x + vertical * a.y + front * a.z) * size;
  }
  V point(V a) const { return base + vec(a); }
  V film(float s, float k) const {
    V blue = mix(V{.04, .42, 1}, V{.84, .075, .66},
                 .5f + .47f * sinf(5 * s + 2 * k + t * .93f));
    V warm = mix(V{1, .064, .015}, V{1, .51, .08},
                 sat(.24f + .73f * s + .33f * cosf(k * 7 + t)));
    return mix(blue, warm, heat);
  }
  void thread(V a, V b, V col, float gain) const {
    wire(a, b, col, gain * strength);
  }
  void plume(V a, V b, V c, V d, V wide, float seed, float energy,
             int steps = 32, int layers = 8) const {
    V prev[16] = {};
    V old{};
    for (int j = 0; j <= steps; j++) {
      float s = j / float(steps);
      V vein = bez(a, b, c, d, s);
      float w = sinf(s * pi) * (.68f + .38f * s);
      V edge = wide * w;
      V tone = film(s, seed);
      float pulse = .6f + .7f * sq(cosf(s * 4 + seed * 3 - 2.1f * t));
      V pale = mix(tone, cream, .18f + .5f * s);
      if (j) {
        thread(old, vein, pale, energy * (.43f + .6f * s) * pulse);
        if (j % 2 == 0 && j > 3) {
          for (int side = -1; side <= 1; side += 2) {
            V root = bez(a, b, c, d, s - .125f);
            thread(root, vein + edge * side, pale, energy * .18f);
          }
        }
      }
      for (int i = 0; i < layers; i++) {
        float k = i * 2.f / (layers - 1) - 1;
        V p = vein + edge * k;
        if (j)
          thread(prev[i], p, tone,
                 energy * (i == 0 || i == layers - 1 ? .66f : .14f) * pulse);
        prev[i] = p;
      }
      if (j > steps / 2 && j % 5 == 1)
        lightAt(vein, .046f * size, cream * (strength * energy * 1.8f));
      old = vein;
    }
  }
  V wingPoint(int side, float span, float back, float lift) const {
    float e = sat((span - 7) / 27);
    float shoulder = .17f + .59f * sinf(phase - .43f * e);
    float wrist = shoulder + .47f * sinf(phase - .85f - 1.05f * e) - .088f;
    float mid = fminf(span, 13), end = span - mid;
    float x = mid * cosf(shoulder) + end * cosf(wrist);
    float y =
        mid * sinf(shoulder) + end * sinf(wrist) + 3.8f * sinf(span * .105f);
    return point(
        {side * x, y + lift, back + 2.1f * cosf(phase - .65f * e) * e});
  }
  void wing(int side) {
    // Layered primary, secondary and covert fans with an independent
    // wingtip phase lag on the upstroke.
    for (int i = 0; i < 26; i++) {
      float k = i / 25.f, edge = powf(k, .8f), spread = sinf(k * pi);
      float m = 3.3f + 11.2f * k, span = 7.3f + 30.7f * edge;
      V root = wingPoint(side, m, 1 + 2 * k, .05f);
      V c = wingPoint(side, span,
                      -14 + 19 * powf(k, 3) - 5 * spread + .48f * sinf(41 * k),
                      -2 + 6 * k + .89f * sinf(phase + 8 * k));
      V a = wingPoint(side, m + 5, 1.1f + 3 * k, 1.2f);
      V b = wingPoint(side, mix(m, span, .82f), -9 + 12 * k - 6 * spread,
                      -.7f + 1.28f * k);
      V w = unit(cross(vertical, c - root)) * (size * (1.36f + .57f * spread));
      plume(root, a, b, c, w, k + .36f * side, .83f + .18f * cosf(i * 1.73f));
    }
    for (int i = 0; i < 21; i++) {
      float k = i / 20.f;
      V p = wingPoint(side, 2.5f + 7.5f * k, 2, 0),
        q = wingPoint(side, 6 + 20 * k, -9 + 11 * k, 2.2f);
      plume(p, wingPoint(side, 6 + 8 * k, 4, .9f),
            wingPoint(side, 5 + 15 * k, 2, 1.6f), q,
            unit(cross(vertical, q - p)) * size * 1.22f, k + .28f, .5f, 21, 5);
    }
    for (int n = 0; n < 4; n++) {
      V prev{};
      for (int j = 0; j <= 80; j++) {
        float k = j / 80.f;
        V a = wingPoint(side, 1.6f + k * 19,
                        1.6f + 1.4f * sinf(3.1f * k) + .26f * n,
                        .3f + sinf(2.3f * k + n * .25f));
        if (j)
          thread(prev, a, mix(cream, film(1, .8f), k), .59f);
        prev = a;
      }
    }
  }
  V neck(float s, float phi, float extra = 0) const {
    V spine =
        bez({0, -.6f, -9}, {0, -.6f, -.1f}, {0, .03f, 4}, {0, 6.8f, 8.1f}, s);
    float w = .26f + 2.19f * bell((s - .48f) * 3.5f) +
              .54f * bell((s - .94f) * 13) + extra;
    V a =
        spine + V{cosf(phi) * w, sinf(phi) * w * 1.12f, -sinf(phi) * w * .42f};
    return point(a);
  }
  void mantle() {
    for (int i = 0; i < 72; i++) {
      float angle = i * tau / 72;
      V prev = neck(0, angle);
      for (int j = 1; j <= 48; j++) {
        float f = j / 48.f;
        V y = neck(f, angle + .85f * sinf(f * 5));
        thread(prev, y, mix(film(f, .7f), cream, f * .7f),
               .225f + .084f * sinf(23 * f + angle + phase));
        prev = y;
      }
    }
    for (int n = 0; n < 9; n++) {
      float k = n / 8.f;
      for (int side = -1; side <= 1; side += 2) {
        V a = neck(.74f, side * .38f);
        V b = point({side * (3 + 2 * k), 1.88f, 4});
        V c = point({side * (1.4f + 4 * k), -1 + 4 * k, -5 * k});
        V d = point({side * (1 + 3 * k), .9f - 6 * k, -3 - 9 * k});
        plume(a, b, c, d, vertical * size * .62f, k, .38f, 18, 5);
      }
    }
    V skull = point({0, 6.73f, 8.06f});
    // Curved beak, two eyes and an asymmetric swept crest.
    for (int j = 0; j < 30; j++) {
      float phi = j * tau / 30;
      V out = vec({cosf(phi) * .79f, sinf(phi) * .64f, 0});
      V a = skull + out, b = point({0, 7.12f, 9.67f}) + out * .89f,
        d = point({0, 5.85f, 11.32f});
      V last = a;
      for (int k = 1; k <= 13; k++) {
        V p = bez(a, b, point({0, 7.46f, 10.96f}), d, k / 13.f);
        thread(last, p, gold, 1.05f);
        last = p;
      }
    }
    for (int s = -1; s <= 1; s += 2) {
      V eye = skull + vec({s * .81f, .26f, .35f});
      lightAt(eye, .28f * size, white * 4 * strength);
      for (int i = 0; i < 7; i++) {
        float k = i / 6.f;
        plume(skull, point({s * 1.f, 8.2f, 8}),
              point({s * (1.3f + 2 * k), 8.1f, 5 - 4 * k}),
              point({s * (.25f + 3.5f * k), 10 + 3 * k + 1.8f * sinf(3 * t + k),
                     2 - 7 * k}),
              vertical * (.36f * size), k, .73f, 21, 6);
      }
    }
  }
  void train() {
    for (int i = -7; i <= 7; i++) {
      float f = i / 7.f, j = fabsf(f),
            lag = (2.65f - 1.1f * j + .26f * cosf(i * 3.1f)) * size;
      V prev[10] = {}, last{};
      for (int n = 0; n <= 86; n++) {
        float u = n / 86.f;
        V past = flight(t - lag * u);
        float flip = sinf(u * 6.05f - 2.76f * t + f * 2.77f);
        V mid =
            mix(base - front * (size * (5 + u * 29)), past, ease(.0, .62f, u));
        float sway = (.7f + 10 * u) * sinf(5 * u - 1.85f * t + 6 * f);
        V p = mid + vec({f * (1 + 5 * u + 6 * u * u) + sway * .46f,
                         -1 + u * (-12 + 7 * flip) + 3 * f * sinf(3 * u + t),
                         -1.6f * u});
        float w = (.08f + 1.7f * bell((u - .86f) * 11) + .54f * sinf(u * pi)) *
                  (1 - ease(.91f, 1, u));
        V wide = (left * cosf(u * 7 - 3 * t + i) +
                  vertical * sinf(u * 7 - 3 * t + i)) *
                 (size * w);
        V co = film(1 - u, f + .3f);
        if (n)
          thread(last, p, mix(cream, co, .74f), .93f);
        for (int m = 0; m < 10; m++) {
          float g = m / 4.5f - 1;
          V a = p + wide * g;
          if (n)
            thread(prev[m], a, co, m == 0 || m == 9 ? .72f : .16f);
          prev[m] = a;
        }
        if (n == 74)
          lightAt(p, .47f * size, mix(cream, ice, 1 - heat) * strength * 2);
        last = p;
      }
    }
  }
  void soar() {
    if (wings <= 0)
      return;
    base = bird;
    strength = wings * (reflecting ? .92f : 1);
    heat = ease(21, 36.7, t);
    phase = (t - 19) * 3.22f + .68f * sinf(1.2f * t);
    size = (.82f + .2f * ease(22, 27, t)) * (1 - .91f * ease(41.3, 45.1, t));
    front = unit(flight(t + .04f) - flight(t - .04f));
    V normal = unit(cross(front, up));
    float bank = .25f * sinf(1.23f * t) + .38f * window(t, 26, 29, 32, 34) -
                 .32f * window(t, 34, 36, 39, 42);
    left = normal * cosf(bank) + unit(cross(normal, front)) * sinf(bank);
    vertical = unit(cross(left, front));
    base += up * (1.05f * cosf(phase));
    train();
    wing(-1);
    wing(1);
    mantle();
    RNG r{58860};
    for (int n = 0; n < 2250; n++) {
      float lag = r() * 2.48f;
      V p = flight(t - lag * size) +
            vec({r.n() * 30, -4 + r.n() * 17 - 5 * lag, r.n() * 10});
      float shine = 1 - lag * .36f;
      lightAt(p, (.025f + .154f * r()) * size,
              mix(cream, gold, r()) * (strength * shine * sq(cosf(t * 3 + n))));
    }
  }
};
void firebird() {
  Firebird birdModel;
  birdModel.soar();
}
void wake() {
  if (t < 42 || t > 49.36f)
    return;
  float k = window(t, 43.6, 44.25, 48.3, 49.35), progress = arcTime(t);
  RNG r{94251};
  for (int i = 0; i < 98; i++) {
    float shift = r.n(), tint = r(), wp = r.n();
    V prev{};
    for (int j = 0; j <= 180; j++) {
      float p = progress * j / 180.f;
      V pos = arcPoint(p), dir = unit(arcPoint(p + .0001f) - pos);
      float amplitude = 19 * sinf(pi * p);
      V q = pos + rightOf(dir) * (shift * amplitude) +
            up * (wp * amplitude * .41f);
      float life = ease(0, .12f, p) * ease(1.02f, .85f, p);
      if (j)
        wire(prev, q, mix(V{.51, .12, .96}, mint, tint),
             life * k * (.077f + sq(p) * .038f));
      prev = q;
    }
  }
  V p = arcPoint(progress);
  float glint = k;
  lightAt(p, 14, mint * glint * 3);
  lightAt(p, 4, white * 14 * glint);
  if (lens.view(p).z > 1)
    star(lens.screen(p), 76, opal * glint * 2, -.14f);
}
