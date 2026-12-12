#pragma once
#include "space.hpp"
// Contractile bell, radial canals, oral arms and trailing tentacles.
// The contraction reaches the margin after the apex. A delayed lateral
// displacement runs down each tentacle, like a wave on a silk thread.
struct Medusa {
  V o, cool, hot;
  float rad, phase, alpha, clock, flatten, length;
  bool solo;
  Rotation tip, bank;
  Medusa(V pos, float size, float age, float gain, int id, float flat = 0)
      : o(pos), rad(size), phase(id * 6.255f + t * .28f), alpha(gain),
        clock(pi * age), flatten(flat), solo(id == 0),
        tip(.14f * sinf(age * 1.51f + id) * (1 - flat)),
        bank(.18f * cosf(age * 1.09f + id * .8f) * (1 - flat)) {
    length = solo ? fminf(2.37f, (pos.y - 15) / (size + .1f)) : 2.26f;
    cool = solo     ? mix(cyan, V{.018f, .86f, .8f}, .5f + .5f * sinf(.86f * t))
           : id % 2 ? cyan
                    : iris;
    hot = solo     ? mix(V{1, .095, .028}, V{1, .025, .29},
                         .5f + .5f * cosf(t * 1.4f))
          : id % 2 ? gold
                   : pink;
  }
  V world(V p) {
    p.y *= 1 - flatten * .96f;
    return o + bank.z(tip.x(p)) * rad;
  }
  V bellAt(float a, float u) {
    float s = sinf(u * 1.76f), c = cosf(u * 1.76f);
    float breath = sinf(clock - 2.21f * u);
    float groove = cosf(11 * a + phase * 2 - .49f * u + breath * .29f);
    float r = s * (.89f + .106f * breath) +
              (.027f * groove + .012f * sinf(44 * a - 2 * clock)) * sq(u);
    float y = (.656f - .116f * breath) * c +
              sq(u) * (.037f * groove + .026f * sinf(3 * a + clock) +
                       .021f * cosf(a * 22 - clock));
    float flowerR = .58f + .214f * groove;
    r = mix(r, flowerR * u, flatten);
    return world(polar(a) * r + up * y);
  }
  void dome() {
    RNG rng{1969};
    int meridians = solo ? 715 : 88, stacks = solo ? 62 : 24;
    // Densely spaced ribbons, with one strong luminous canal per lobe.
    for (int i = 0; i < meridians; i++) {
      float a = tau * i / meridians;
      float lineWeight =
          solo ? .047f + .119f * sq(sq(cosf(a * 11 - .37f * clock))) : .16f;
      bool vein = (i % (meridians / 11) == 0);
      float branch = sin(22 * a + phase);
      V prev = bellAt(a, 0);
      for (int j = 1; j <= stacks; j++) {
        float u = (float)j / stacks,
              angle = a + .036f * cosf(4 * u - clock * .73f) +
                      .013f * sinf(11 * u + clock) * branch;
        V point = bellAt(angle, u);
        float k = ease(.3f, .98f, u);
        V c = mix(cool, hot, k);
        float glint = sq(sq(.5f + .5f * cosf(u * 19 - clock * 2 + branch)));
        float dotChance = rng();
        float intensity =
            (lineWeight * (.7f + glint * 1.61f) + (vein ? .49f : 0)) *
            (.28f + .72f * u);
        wire(prev, point, vein ? mix(c, cream, .32f) : c, alpha * intensity);
        if (solo && dotChance < .098f) {
          lightAt(point, rad * (.0012f + .0042f * rng()),
                  mix(c, white, rng()) * alpha, .28f);
        }
        prev = point;
      }
    }
    int cols = solo ? 516 : 80;
    for (int j = 0; j < (solo ? 51 : 10); j++) {
      float u = 1 - .29f * sq(j / (solo ? 51.f : 10.f));
      V prev{};
      for (int i = 0; i <= cols; i++) {
        float a = i * tau / cols;
        V p = bellAt(a, u + .024f * sinf(22 * a - 2 * clock + u * 19) * sq(u));
        if (i)
          wire(prev, p, j % 9 == 0 ? cream : mix(hot, iris, (1 - u) * 3),
               alpha * (j == 0 ? 1.6f
                        : solo ? .13f
                               : .26f));
        if (solo && j == 0 && i % 5 == 0)
          lightAt(p, .38f, cream * (alpha * 1.8f), .2f);
        prev = p;
      }
    }
    // The four inner rosettes are visible through the translucent outer bell.
    for (int side = 0; side < (solo ? 6 : 4); side++) {
      float a = tau * side / (solo ? 6 : 4) + phase;
      V u = polar(a), v = rightOf(u);
      for (int k = 0; k < (solo ? 37 : 8); k++) {
        V c = mix(hot, gold, k / 37.f);
        V prev{};
        int steps = solo ? 82 : 24;
        for (int j = 0; j <= steps; j++) {
          float q = j * tau / steps,
                breath = 1 + .105f * sinf(clock - q * .36f);
          float scale = .55f + .45f * k / 37;
          V p = u * ((.29f + .22f * scale * cosf(q)) * breath) +
                v * (.141f * scale * sinf(q) * breath);
          p.y =
              .205f + .11f * sinf(q + clock) + .068f * cosf(2 * q + k * .034f);
          V w = world(p);
          if (j)
            wire(prev, w, c, .214f * alpha);
          prev = w;
        }
      }
    }
    lightAt(world(up * .18f), rad * .65f, hot * (alpha * .19f), 0, 480);
  }

  void veil() {
    if (length < .01f)
      return;
    RNG rd{548031};
    int arms = solo ? 241 : 29, steps = solo ? 96 : 30;
    for (int i = 0; i < arms; i++) {
      float a = tau * i / arms, reach = length * (.43f + .57f * rd()),
            freq = rd() * 9 + 8, seed = rd() * 7;
      float inner = .46f + .4f * rd();
      V c = mix(cool, hot, rd()), prev{};
      bool trace = i % 11 == 0;
      for (int j = 0; j <= steps; j++) {
        float u = j / float(steps), loose = 1 - expf(-u * 5);
        float q = u * freq - clock + seed;
        float d =
            (inner + .081f * sinf(clock - 2 - 6 * u)) * (1 - loose * .68f) +
            .125f * loose * cosf(q);
        V p = polar(a + .6f * loose * sinf(.67f * q) + .6f * u) * d;
        p.y = -.018f - reach * u + .037f * sinf(11 * a - clock - 5 * u);
        p.x +=
            loose * (.22f * sinf(5 * u - clock * .59f) + .048f * cosf(4 * q));
        p.z += loose * (.22f * cosf(5 * u - t) + .04f * sinf(3 * q));
        V w = world(p);
        float strength =
            alpha * (1 - flatten) * (.8f - .59f * u) * (.64f + .42f * cosf(q));
        if (j)
          wire(prev, w, trace ? white : c,
               strength * (trace  ? .83f
                           : solo ? .38f
                                  : .63f));
        if (solo && trace && j % 7 == 1)
          lightAt(w, rad * .004f, c * (strength * 3));
        prev = w;
      }
    }
    // Pleated oral arms twist in pairs, with ruffled luminous edges.
    for (int i = 0; i < (solo ? 8 : 4); i++) {
      float a = phase + i * tau / (solo ? 8 : 4);
      for (int k = -16; k <= 16; k += solo ? 1 : 6) {
        float edge = k / 16.f;
        V prev{};
        for (int j = 0; j <= steps; j++) {
          float u = j / (float)steps;
          float q = u * 13 - clock * .95f + a;
          float fold =
              edge * (.077f + .042f * cosf(16 * u - 1.4f * clock)) * (1 - u);
          float twist =
              q * 1.32f + .85f * cosf(53 * u + sin(q) * 2 + edge * .99f);
          V p = polar(a + .46f * cosf(q)) * (.147f + .18f * u) +
                polar(twist) * fold;
          p.y = .14f - length * .79f * u + .047f * edge * cosf(twist * 2.31f);
          p.x += .19f * u * sinf(6 * u - t * 1.36f);
          p.z += .18f * u * cosf(u * 5 - clock * .76f);
          V w = world(p);
          V c = mix(cream, hot, .5f + .5f * sinf(a + u * 11 - clock));
          if (j)
            wire(prev, w, c,
                 (k == 16 ? .62f : .087f) * alpha * (1 - flatten) *
                     (1 - .74f * u));
          prev = w;
        }
      }
    }
  }
  void swim() {
    if (rad < .26f || alpha < .003f)
      return;
    V q = lens.view(o);
    if (q.z < -rad || fabsf(q.x) > .8f * q.z + 2 * rad ||
        fabsf(q.y) > .5f * q.z + 3 * rad)
      return;
    veil();
    dome();
  }
};
void ballet() {
  float grow = ease(24.12f, 30.8f, t), fold = ease(37.31f, 41.53f, t);
  float lift = (91 * grow + 18 * ease(30, 36.8, t)) * (1 - fold);
  float beat = sinf(pi * t);
  float h =
      18 * (1 - fold) + lift + grow * (2.9f + 2.66f * beat) * (1 - fold) + 1;
  float radius = 4 * ease(24, 25, t) + 46 * ease(24.7f, 29.8f, t) + 28 * fold;
  V position =
      V{7 * cosf(t * .87f), 0, 6 * sinf(t * .63f)} * (grow * (1 - fold)) +
      up * h;
  Medusa hero(position, radius, t, flower, 0, fold);
  hero.swim();
  // The soloist is joined by a circular school. Local phase offsets prevent
  // synchronised motion and carry each group around a different orbit.
  for (int i = 0; i < 31; i++) {
    float seed = hash(i, 13);
    float start = 27.8f + seed * 6;
    float f = ease(start, start + 4.2f, t);
    float a = tau * (i / 31.f) + .22f * sinf(i * 3.34f) + .127f * (t - start);
    float r = 95 + 83 * hash(i, 1);
    V p = polar(a) * r;
    p.y = 12 + f * (39 + 98 * hash(i, 8)) + 3 * sinf(pi * t + i);
    float fade = f * ease(39.8, 36.5 + seed, t) * ease(50, 97, lens.view(p).z);
    V view = lens.screen(p), center = lens.screen(position);
    float d = mag(V{view.x - center.x, (view.y - center.y) * .81f, 0});
    float avoid = radius * lens.f / lens.d + lens.f * 12 / fmaxf(48, view.z);
    fade *= ease(.66f * avoid, 1.16f * avoid, d);
    Medusa small(p, f * (7 + 9 * hash(i, 4)), t + seed * 19, .81f * fade,
                 i + 1);
    small.swim();
  }
  // Pulses radiate out through the floating bus below the bell.
  float k = window(t, 24.4, 27, 36.6, 40.5);
  if (k <= 0)
    return;
  for (int i = 0; i < 17; i++) {
    float p = fract(t * .316f - i / 17.f);
    V prev{};
    for (int j = 0; j <= 420; j++) {
      float a = tau * j / 420;
      float r = 14 + 190 * p;
      float y = 21 +
                sq(.5f + .5f * cosf(a * 11 - 3 * t + p * 15)) * 12 * (1 - p) +
                .78f * sinf(39 * a + 7 * t);
      V point = polar(a) * r + up * y;
      if (j)
        wire(prev, point, mix(cyan, iris, p),
             k * (.23f + .4f * sq(cosf(p * 7))) * (1 - p));
      prev = point;
    }
  }
}
