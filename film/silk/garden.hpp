#pragma once
#include "light.hpp"

// A wind field pulls the weft into loose skeins along a curved spine.
void wake(float t, float cx, float cy, float intensity, float tilt,
          float zoom = 1) {
  RNG rng{15324};
  Rotation rot(tilt);
  for (int layer = 0; layer < 3; layer++)
    for (int i = 0; i < 195; i++) {
      float u = rng(), v = rng.n(), k = rng(), w = rng(),
            phase = t * .56f + layer * 1.8f;
      V dye = mix(layer == 0 ? rose : ember, cream, powf(k, 3));
      float strength = (.006f + .07f * powf(w, 6)) * intensity;
      V prev{};
      for (int j = 0; j <= 185; j++) {
        float f = j / 185.f;
        float x = 1420 * (f - .5f);
        float y = cosf(f * 7 + phase * .41f + u * 1.25f) * (85 + 55 * layer) +
                  sinf(f * 10 + phase + u * .4f) * 33;
        y += v * (14 + 50 * sq(sinf(f * 5 + phase + u))) +
             (u - .5f) * (60 + 100 * layer) + layer * 50;
        V p = V{cx, cy, 0} + rot.z({x * zoom, y * zoom, 0});
        float opacity =
            4 * f * (1 - f) * sq(.55f + .45f * cosf(13 * f + u + phase));
        float wave = bell((f - .5f - .27f * sinf(u + phase)) / .14f);
        V c =
            dye * (strength * (.11f + opacity + .64f * wave) * ease(0, .4f, f));
        if (j)
          line(prev, p, c);
        if (rng() < .11f) {
          float radius = .33f + 1.64f * sq(rng());
          spark(p + V{rng.n(), rng.n(), 0} * (7 + 42 * rng()), radius,
                c * (rng() * 55));
        }
        prev = p;
      }
    }
}

void glitter(float t, float cx, float cy, float spread, float strength) {
  RNG rng{76221};
  for (int i = 0; i < 2650; i++) {
    float u = rng(), a = u * 5.2f - 1.6f + .09f * t;
    float r = .88f + rng.n() * .42f;
    V p = V{cx, cy, 0} + V{cosf(a), sinf(a), 0} * (r * spread);
    float g = sq(rng()) * strength * sq(sinf(.97f * t + u * 526));
    V c = mix(ember, cream, rng()) * g;
    if (i % 79 == 0)
      star(p, rng() * 15 + 6, c, .39f);
    else if (i % 34 == 0)
      spark(p, rng() * 41 + 4, c * .036f, .68f);
    else
      spark(p, .45f + 2.6f * sq(rng()), c * 1.8f);
  }
}
void spindle(float t, V center, float zoom, float open, float opacity) {
  // Strands orbit the long axis of a chrysalis and unwind with different
  // delays.
  RNG rng{720};
  Rotation roll(-.21f + .08f * sinf(t * .75f) + open * .5f);
  for (int i = 0; i < 630; i++) {
    float a = rng() * tau, b = rng(), c = rng(),
          spin = (i % 2 ? 1 : -1) * (1.1f + 2.1f * b);
    float f = ease(.09f * b, .8f + .2f * c, open);
    float radius = (i < 475 ? .94f : .83f) + .22f * rng.n();
    float freq = 1 + rng() * 3, phi = rng() * tau;
    V prev{};
    for (int j = 0; j <= 118; j++) {
      float u = j / 118.f, s = (u - .5f) * 2;
      float v = s * 1.25f;
      float theta = a + spin * s * 1.5f + t * (i % 2 ? .79f : -.51f) +
                    f * (3.f + 1.3f * s);
      float r =
          radius * (.022f + powf(fmaxf(0, 1 - sq(v)), .67f)) * (1 + .13f * v);
      r += .12f * sinf(phi + s * freq + t) * sq(c) + .056f * cosf(s * 9 + phi);
      float z = cosf(theta) * r;
      V p = {r * 174 * sinf(theta), v * 338, z * 194};
      p.x += f * (sinf(theta) * 520 + s * 87);
      p.y += f * (cosf(theta) * 563 - s * 228);
      p.z += f * 753 * sinf(phi + v);
      p = center + roll.z(p) * (zoom / (1 - .00044f * p.z));
      float k = .16f + .84f * sq(.5f + .5f * cosf(theta - .7f));
      float g = bell(7 * (s + .8f - 1.6f * fract(t * .56f + c * .47f)));
      V col = mix(i % 3 ? ember : rose, cream, b * b) *
              ((.05f + .74f * powf(c, 5)) * k * (.56f + 2.1f * g) * opacity *
               ease(1, .67f, fabsf(s)));
      if (j)
        line(prev, p, col);
      if (rng() < .069f)
        spark(p + V{rng.n(), rng.n(), 0} * 5, zoom * (.5f + 2 * rng()),
              col * 8);
      prev = p;
    }
  }
  for (int i = 0; i < 4600; i++) {
    float a = rng() * tau + t * .44f, f = fract(rng() + t * .135f);
    float x = cosf(a) * (22 + 90 * sq(sinf(pi * f)) + open * 585) * rng();
    V p =
        center + roll.z({x, 520 * (f - .5f) + open * 490 * sinf(a), 0}) * zoom;
    spark(p, (.54f + 1.93f * sq(rng())) * zoom,
          mix(ember, cream, rng()) * (opacity * sq(sinf(pi * f))));
  }
  star(center, 60 * zoom, cream * (opacity * (.6f + 2.3f * open)), t * .28f);
  spark(center, zoom * (340 + 240 * open), ember * (opacity * .22f));
}

constexpr V blue{.068f, .42f, .79f}, ice{.46f, .81f, .95f};
void flower(V center, float size, float tilt, float yaw, float turn,
            float bloom, float power, int quality, float time, int index) {
  // Five whorls of pleated petals. Each filament has a separate midrib,
  // edge lift and roll. The outer whorls unfurl before the inner ones.
  Rotation spin(turn), rx(tilt), ry(yaw);
  auto map = [&](V v) {
    V p = ry.y(rx.x(spin.z(v)));
    return center + p * (size / (1 - .18f * p.z));
  };
  RNG rng{unsigned(147 + index * 3751)};
  bool cold = index % 4 == 1;
  int layers = quality > 30 ? 5 : 3;
  for (int layer = 0; layer < layers; layer++) {
    int petals = 15 - layer * 2;
    float age = ease(layer * .072f, .78f + layer * .055f, bloom);
    for (int i = 0; i < petals; i++) {
      float theta = tau * i / petals + layer * 2.4f + .073f * rng.n();
      float length = (1 - layer * .146f) * (.98f + .085f * rng.n());
      float reach = (1 - age) * 1.74f + .21f * layer + .17f * rng.n() +
                    .098f * cosf(theta * 3 + time * 2);
      Rotation petal(theta);
      for (int j = 0; j < quality; j++) {
        float q = mix(-1, 1, float(j) / (quality - 1)), r = rng(), v = rng.n();
        float edge = powf(fabsf(q), 6);
        float wide = length * (.22f + layer * .023f) * q;
        float a =
            length * (1 - .29f * sq(q) + .025f * cosf(q * 12) + .025f * v);
        float angle = reach + sq(q) * .17f;
        float peak = .29f + .19f * rng() + .35f * age;
        V prev = center;
        int steps = quality >= 30 ? 32 : 12;
        for (int k = 1; k <= steps; k++) {
          float f = float(k) / steps;
          float arc = angle + .38f * cosf(f * pi) - .23f * f;
          float pleat = .017f * sinf(q * 18 + theta + f * 2);
          V p = petal.z(
              {.051f + a * f * cosf(arc) + .083f * f,
               wide * sinf(2.28f * f) * (.56f + .65f * f),
               a * f * sinf(arc) + (.15f * sq(q) + pleat) * f + .033f * layer});
          p = map(p);
          float ridge = .17f + powf(r, 6) * 1.29f + .35f * edge;
          float gloss = bell((f - peak + .15f * sq(q)) * 8);
          float k0 = ridge * power *
                     (.035f + .36f * gloss + .51f * edge * sq(f) +
                      .36f * powf(f, 14)) *
                     f;
          V col = mix(cold ? blue : ruby, cold ? ice : mix(ember, gold, gloss),
                      sat(.16f + gloss * .69f + .95f * edge));
          if (j == 0 || j == quality - 1)
            col = mix(col, cold ? ice : cream, .53f);
          line(prev, p, col * k0);
          if (k == steps || rng() < .033f) {
            float energy = (k == steps ? .73f : .14f + gloss) * ridge;
            spark(p, .63f + sq(rng()) * (quality > 30 ? 2.4f : 1.45f),
                  col * (energy * power));
          }
          prev = p;
        }
      }
    }
  }
  for (int i = 0; i < quality * 4; i++) {
    float angle = rng() * tau, r = (.055f + .19f * rng()) * (.3f + .9f * bloom);
    float height = .18f + rng() * .28f;
    V p = map({r * cosf(angle), r * sinf(angle), height});
    line(center, p, gold * (power * .28f));
    spark(p, (.65f + 2.7f * rng()) * fminf(2, size / 180),
          mix(gold, cream, rng()) *
              (power * (.2f + sq(sinf(time * 3 + i)) * 2)));
  }
  spark(center, size * .46f, (cold ? blue : ember) * (.23f * power));
}

// A tracking shot just above a floor of flower stems and seed lights.
// Geometry is wrapped behind the camera in world space.
void field(float time, float travel, float strength, float bank) {
  Rotation roll(bank);
  auto world = [&](float x, float y, float z) {
    float mag = 960 / z;
    return V{960, 468, 0} + roll.z({x * mag, y * mag, z});
  };
  RNG rng{8459};
  for (int i = 0; i < 19500; i++) {
    float x = rng.n() * 2700;
    float z = 170 + fract(rng() - travel / 5100.f) * 5100.f;
    float y = 398 + 136 * sinf(.003f * x + z * .002f + time) + rng.n() * 113;
    float k = rng(), f = powf(1150 / z, .68f);
    V p = world(x, y, z);
    float glow = strength * ease(5100, 3400, z) * (.05f + sq(k)) *
                 (.36f + sq(sinf(time + k * 71)));
    V c = mix(blue, ice, k * k) * glow;
    float b = fmaxf(0, f - 1.7f);
    spark(p, f * (.68f + 1.7f * sq(k)) + 5 * b, c * (1 / (1 + sq(b) * 7)),
          .35f);
    if (i % 4 == 0) {
      V q = world(x + 48 * sinf(time + z * .01f), y + 210, z);
      line(p, q, c * .065f);
    }
  }
  for (int i = 0; i < 78; i++) {
    float z = 220 + fract((i + rng() * .65f) / 78 - travel / 6100.f) * 6100;
    float f = rng();
    float x = (i % 2 ? 1 : -1) * (603 + f * 1440);
    float y = 430 - 305 * rng() + 111 * sinf(.002f * z + time + i);
    float r = 129 + 176 * sq(rng());
    V p = world(x, y, z);
    float size = r * 960 / z;
    float energy = strength * ease(5790, 2200, z) * ease(284, 510, z);
    if (energy < .003f || fabsf(p.x - 960) > 980 + size * 1.3f ||
        p.y > 1120 + size)
      continue;
    V a = world(x - 62, y + 2450, z), b = world(x + 85, y + 440, z),
      c = world(x + 67, y + 181, z);
    for (int j = 0; j < 9; j++) {
      V q = p;
      for (int k = 1; k <= 18; k++) {
        V v = bez(p, c + V{(j - 4) * 7.f, 0, 0}, b, a, k / 18.f);
        line(q, v, blue * (.18f * energy));
        q = v;
      }
    }
    flower(p, size, .73f + .37f * cosf(i), -.49f * sinf(i), i + time * .23f,
           ease(4180, 1050, z), energy * .68f, 10, time, i);
  }
}
