#pragma once
#include "light.hpp"

// Swallowtail. The rim of each pair of wings is made from separate lobes.
// Coordinates run from the costa to the inner margin, then from the hinge to
// the rim.
struct Lobe {
  V p, c, d;
};
const Lobe fore[] = {{{.028, -.08, 0}, {.18, -.5, 0}, {.65, -.80, 0}},
                     {{.976, -.888, 0}, {1.063, -.909, 0}, {1.006, -.835, 0}},
                     {{1.004, -.67, 0}, {.986, -.61, 0}, {.96, -.59, 0}},
                     {{.968, -.496, 0}, {.924, -.43, 0}, {.916, -.4, 0}},
                     {{.922, -.324, 0}, {.868, -.29, 0}, {.851, -.23, 0}},
                     {{.862, -.18, 0}, {.801, -.143, 0}, {.788, -.10, 0}},
                     {{.787, -.045, 0}, {.746, -.043, 0}, {.716, -.007, 0}},
                     {{.705, .049, 0}, {.667, .048, 0}, {.64, .08, 0}},
                     {{.620, .11, 0}, {.55, .165, 0}, {.477, .169, 0}},
                     {{.376, .134, 0}, {.26, .092, 0}, {.11, .024, 0}},
                     {{.026, -.03, 0}, {}, {}}};
const Lobe hind[] = {{{.036, -.05, 0}, {.23, -.08, 0}, {.51, -.07, 0}},
                     {{.69, .015, 0}, {.768, .061, 0}, {.75, .176, 0}},
                     {{.717, .227, 0}, {.655, .254, 0}, {.652, .312, 0}},
                     {{.664, .362, 0}, {.59, .37, 0}, {.554, .438, 0}},
                     {{.58, .506, 0}, {.494, .49, 0}, {.467, .555, 0}},
                     {{.483, .624, 0}, {.409, .599, 0}, {.397, .625, 0}},
                     {{.394, .7, 0}, {.392, .835, 0}, {.518, 1.014, 0}},
                     {{.556, 1.063, 0}, {.364, 1, 0}, {.323, .638, 0}},
                     {{.268, .694, 0}, {.206, .734, 0}, {.164, .695, 0}},
                     {{.171, .638, 0}, {.063, .67, 0}, {.04, .546, 0}},
                     {{.087, .495, 0}, {.08, .33, 0}, {.062, .137, 0}},
                     {{.023, -.02, 0}, {}, {}}};
V rim(bool back, float u) {
  int i = fminf(int(u), back ? 11 : 9);
  auto list = back ? hind : fore;
  auto &l = list[i];
  return bez(l.p, l.c, l.d, list[i + 1].p, u - i);
}
struct Pose {
  V center;
  float size, roll, pitch, yaw, fold, phase;
  float growth = 1, shine = 1, wave = 0;
};
struct Butterfly {
  Pose s;
  Rotation roll, pitch, yaw;
  float t;
  Butterfly(Pose p, float time)
      : s(p), roll(p.roll), pitch(p.pitch), yaw(p.yaw), t(time) {}
  V project(V v) const {
    V a = roll.z(pitch.x(yaw.y(v)));
    float zoom = s.size / (1 - a.z * .17f);
    return s.center + V{a.x * zoom, a.y * zoom, a.z * s.size};
  }
  V point(V edge, bool back, int side, float f, float u, float bend) const {
    V root{.018f, back ? .008f : -.065f, 0};
    V p = mix(root, edge, f);
    float arch = f * (1 - f);
    p.y += arch * (back ? -.07f : -.31f) + bend * arch;
    p.x += arch * (back ? .20f : -.1f) - bend * arch * .45f;
    p.z += arch * (back ? .07f : .31f) +
           (.028f * cosf(u * pi) + .02f * sinf(7 * f + s.phase)) * f * f;
    float delay = .34f * p.x + .41f * p.y;
    float flex = s.fold + delay * s.wave - .12f * p.x +
                 (.115f + .07f * cosf(s.phase)) * p.y;
    p = Rotation(flex).y(p);
    p.x *= side;
    return project({p.x, p.y, -p.z});
  }
  void wing(bool b, int side, int count) {
    int n = b ? 12 : 10;
    RNG rand{uint32_t(b ? 12144 : 6648)};
    float opacity = s.shine * (b ? .87f : 1.f);
    for (int i = 0; i < count; i++) {
      rand.s = 427371u * (i + 7) + (b ? 12144 : 6648);
      float u = rand() * n;
      bool vein = i >= count * .89f;
      if (vein)
        u = 1 + (i % (n - 1)) + .013f * rand.n();
      float k = fract(u);
      float ripple = cosf(k * tau);
      float lightAngle = .53f + .47f * cosf(5.7f * u / n + s.roll +
                                            side * s.yaw * 2 + s.phase * .5f);
      float accent = .5f + .5f * sinf(5 * u / n + side * 1.4f + s.phase * .45f);
      float depth = rand(), band = rand(), bend = rand.n() * .07f;
      if (vein)
        bend *= .18f;
      V edge = rim(b, u);
      float curl = rand.n() * .01f;
      edge.y += curl;
      edge.x -= curl * .5f;
      float width = opacity * (.12f + .55f * depth + 1.3f * powf(depth, 10)) *
                    mix(.29f, 1.16f, lightAngle);
      float r0 = .011f + .045f * rand();
      float r1 = 1.f - .036f * rand();
      if (!vein && band > .82f)
        r0 = .67f + .26f * rand();
      if (!vein && band < .2f)
        r1 = .24f + .43f * rand();
      r1 *= ease(0, 1, s.growth * 1.77f - .53f * band - .19f * u / n);
      if (r1 <= r0)
        continue;
      float flash = s.wave * .014f;
      V prev = point(edge, b, side, r0, u, bend);
      int steps = 8 + int((r1 - r0) * (count > 200 ? 46 : 16));
      for (int j = 1; j <= steps; j++) {
        float r = mix(r0, r1, float(j) / steps);
        V p = point(edge, b, side, r, u, bend + flash * sinf(5 * r + u * 2));
        float gleam = bell(
            (r - .51f - .16f * cosf(u * .49f + side * 1.f + s.phase * .57f)) /
            .085f);
        float pearl =
            bell((r - .80f - .085f * ripple + .026f * cosf(4 * u)) / .046f);
        float edgeLight = bell((r - .959f) / .038f);
        float glint =
            bell((r - s.wave * .17f - .275f - .048f * sinf(2 * u)) / .036f);
        float w = width * (.03f + sq(r) * .057f + gleam * .34f + pearl * .22f +
                           edgeLight * .31f + glint * .085f);
        V dye = mix(rose, gold,
                    sat(.03f + .44f * accent + .29f * ripple + .58f * gleam -
                        .35f * r));
        if (vein) {
          w = width * (.16f + gleam * .6f + edgeLight * .2f);
          dye = mix(ember, cream, .47f + .42f * sinf(r * 8 + u * 1.7f));
        } else if (band > .93f)
          dye = cream;
        w *= .11f + .89f * ease(0, .27f, r);
        line(prev, p, dye * w);
        if (count > 200) {
          rand.s = 13731527u * (i + 1) + 101013u * j;
          float f = rand();
          float shine =
              pearl * 2.3f + edgeLight * 3.f + glint * .25f + gleam * .37f;
          if (f < .086f + .16f * shine) {
            float radius = rand(), jitter = rand.n();
            V q = p + V{jitter, rand.n(), 0} * (s.size * .012f);
            V color = mix(dye, cream, rand());
            spark(q, (.54f + sq(radius) * 1.24f) * sqrtf(s.size / 425.f),
                  color * (width * (.14f + shine) *
                           (.42f + sq(sinf(t * 3.6f + 34 * u + j)))));
          }
        }
        prev = p;
      }
    }
    rand.s = 7215;
    if (s.growth < .65f)
      return;
    float g = ease(.65f, 1, s.growth);
    int res = count > 200 ? 68 : 15;
    for (int row = 0; row < (count > 200 ? 7 : 1); row++) {
      V prev{};
      for (int i = 0; i <= res * n; i++) {
        float u = float(i) / res;
        float r = 1 - .004f * row * row + .004f * sinf(u * 6 + row) * row;
        float shine = .47f + .44f * cosf(1.86f * u + t * 1.7f + side);
        V p = point(rim(b, u), b, side, r, u, 0);
        if (i)
          line(prev, p,
               mix(ember, cream, shine) *
                   ((row == 0 ? 1.06f : .28f) * (.35f + shine) * opacity * g));
        if (row < 2 && count > 200) {
          float k = rand();
          V q = p + V{rand.n(), rand.n(), 0} * (8 * row + 3);
          spark(q, 1.6f * rand() + .35f,
                cream * ((.25f + 2 * k) * g * opacity * shine));
          if (k > .992f)
            star(q, 7 + 10 * shine, gold * (shine * g * opacity), .28f);
        }
        prev = p;
      }
    }
    if (count < 200)
      return;
    // A chain of vermilion and gold eyes, nested in the marginal cells.
    for (int i = 1; i < (b ? 11 : 9); i++) {
      float u = i + .51f;
      if (b && (i == 7 || i == 8))
        continue;
      for (int k = 0; k < 13; k++) {
        float r = .87f + rand.n() * .012f;
        float wide = .28f + .062f * rand.n(), high = .057f + rand.n() * .012f;
        V prev{};
        for (int j = 0; j <= 31; j++) {
          float a = tau * j / 31, v = u + wide * cosf(a);
          V p = point(rim(b, v), b, side, r + high * sinf(a), v, 0);
          V c =
              mix(rose, cream, sq(.5f + .5f * sinf(a))) * (.16f * opacity * g);
          if (j)
            line(prev, p, c);
          if (rand() > .8f)
            spark(p, rand() * 2, c * 6);
          prev = p;
        }
      }
    }
  }
  void body() {
    RNG rand{147};
    for (int i = 0; i < 66; i++) {
      float a = i * tau / 66;
      V prev{};
      for (int j = 0; j <= 60; j++) {
        float f = j / 60.f, y = mix(-.176f, .406f, f);
        float r = (.018f + .021f * bell((y + .062f) * 12) +
                   .017f * bell((y + .146f) * 65)) *
                  (1 - .84f * powf(f, 3.f)) * (.86f + .14f * sinf(y * 125));
        V p = project({r * cosf(a), y, r * sinf(a) + .066f * f * f});
        float gloss = .05f + sq(cosf(a)) * sq(cosf(a)) *
                                 (.15f + sq(cosf(30 * y + .54f * a)));
        if (j)
          line(prev, p, mix(ember, cream, rand()) * (gloss * s.shine * .45f));
        prev = p;
      }
    }
    for (int side = -1; side <= 1; side += 2) {
      V prev{};
      for (int i = 0; i <= 100; i++) {
        float f = i / 100.f;
        auto p = project(
            bez({side * .011f, -.155f, .02f}, {side * .039f, -.31f, .08f},
                {side * .179f, -.56f, .03f},
                {side * .236f, -.583f + .035f * sinf(t * 2 + side), .092f}, f));
        if (i)
          line(prev, p, cream * (s.shine * 1.2f));
        if (i > 92)
          spark(p, 1.92f, cream * (s.shine * 1.4f));
        prev = p;
      }
    }
  }
  void draw(int count = 680) {
    for (int side = -1; side <= 1; side += 2) {
      wing(true, side, count);
      wing(false, side, count);
    }
    body();
  }
};
