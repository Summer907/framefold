#pragma once
#include "optics.hpp"
struct Tower {
  V p;
  float h, half, seed, jitter;
  bool terrace;
};
Tower towers[14000];
int total = 0;
void skyline() {
  if (total)
    return;
  RNG r{1607553};
  for (int j = -54; j <= 57; j++)
    for (int i = -78; i <= 78; i++) {
      V p{i * 5.87f, 0, j * 5.87f};
      bool terraced = facetAt(p.x, p.z) != 0;
      if (!terraced && ((i & 1) || (j & 1) || r() < .16f))
        continue;
      float d = fabsf(p.x - street(p.z)), k = r(), l = r();
      float hub = hash(int(floorf(i * .125f)), int(floorf(j * .125f)));
      float altitude = (7 + 22 * r() + 85 * sq(sq(r()))) * (.65f + .55f * hub);
      if (!terraced)
        altitude *= .85f;
      float canyon = ease(20, 80, d);
      altitude *= .62f + .47f * canyon;
      if (p.z < 62)
        altitude *= .50f;
      towers[total++] = {
          p, altitude, (terraced ? 2.72f : 5.31f) * (.59f + .4f * r()),
          k, l,        terraced};
    }
}
float coverage(V p) {
  float d = fabsf(p.x - street(p.z));
  float gap = 18 + 9 * window(p.z, 6, 44, 118, 164);
  return mix(ease(gap, gap + 8, d) +
                 ease(12, -42, p.z) * (1 - ease(gap, gap + 8, d)),
             1, abstract);
}
V lamp(float g) {
  return g < .24f   ? ice
         : g < .37f ? mint
         : g < .53f ? iris
         : g < .69f ? peach
         : g < .8f  ? pink
                    : cyan;
}
void outskirts() {
  float a = window(t, 8, 12, 40.4, 44);
  if (!a)
    return;
  for (int i = 0; i < 2100; i++) {
    float seed = hash(i, 212), d = hash(i, 6), r = 510 + 755 * seed;
    V e = polar(i * 2.399963f), p = e * r;
    if (lens.view(p).z < 0)
      continue;
    float high = a * (24 + 114 * sq(d) + 30 * hash(i, 43));
    V haze = mix(V{.026, .024, .088}, V{.16, .089, .134}, dawn);
    V body =
        mix(haze, mix(V{.063, .041, .117}, V{.37, .125, .086}, dawn), seed);
    V u = rightOf(e) * (8 + 9 * seed), b = e * (10 + 8 * d);
    V y = up * high;
    box(p + y * .5f, u, b, y * .5f, body, body * 1.36f);
    V col = mix(lamp(hash(i, 30)), peach, dawn);
    wire(p + y - b - u, p + y - b + u, col, .32f * a);
    if (seed < .59f) {
      wire(p + y - b - u, p - b - u, col, .18f * a);
      for (int j = 1; j < 14; j++) {
        float r = hash(j + 241, i);
        if (r > .44f) {
          V floor = p - b * 1.03f + y * (j * .069f);
          wire(floor - u * .92f, floor + u * .38f, col, a * (r - .38f) * .58f);
        }
      }
    }
    if (d > .77) {
      wire(p + y, p + y + up * (17 * a), peach, .25f * a);
      lightAt(p + y + up * (17 * a), .92f, peach * (a * .83f));
    }
  }
}
void buildings() {
  skyline();
  float flat = ease(45.1, 48.5, t);
  float drift = window(t, 16, 19, 43, 46);
  float off = 1 - ease(39.6, 45.7, t);
  for (int i = 0; i < total; i++) {
    const Tower &b = towers[i];
    V p = b.p;
    float open = coverage(p), m = b.seed, k = b.jitter;
    float height = city * open * (b.terrace ? 1 : off);
    if (height < .006f)
      continue;
    float grow = .22f + .78f * ease(6.1 + m * 1.23f, 9.5 + m * 1.6f, t);
    float H = b.h * height * grow * mix(1, .11f, flat);
    V q = lens.view(p + up * (H * .5f));
    float pad = H * .55f + 10;
    if (q.z < -pad || fabsf(q.x) > .79f * q.z + pad ||
        fabsf(q.y) > .46f * q.z + pad)
      continue;
    float v = 1 / (1 + .000026f * sq(fmaxf(q.z - 65, 0)));
    float w = mix(b.half, 2.76f, flat) * (b.terrace ? 1 : ease(0, .53f, off)) *
              ease(0, .6f, open);
    if (w < .01f)
      continue;
    V a = X * w, d = Z * w, y = up * H;
    float ghost = drift * sq(fres(mag(bird - p - y), 85));
    float day = dawn * (.55f + .43f * m) * (.28f + .72f * v);
    V hue = mix(lamp(m), gold, .56f * dawn);
    float flicker = .85f + .15f * sinf(2.7f * t + 10 * k);
    V strip = (hue * (.25f + .65f * k) + peach * (ghost * 1.93f)) * flicker *
              height * (v + .27f * abstract) * (1 - flat * .83f);
    V fog = mix(V{.013, .032, .092}, V{.13, .071, .133}, dawn);
    V pane = V{.002, .007, .028} * (1 + k) + hue * (.016f * m) +
             peach * (ghost * .127f + day * .06f);
    V wall = mix(fog, pane, .17f + .83f * v);
    V paper = b.terrace ? emblem(p.x, p.z) : royal;
    V top = mix(wall * 1.18f + strip * .082f + cream * (day * .135f),
                paper * paper * (.76f + .34f * m), abstract);
    wall = mix(wall, paper * paper * .54f, abstract);
    box(p + y * .5f, a, d, y * .5f, wall, top);
    if (v < .062f && !b.terrace)
      continue;
    V U = a * (lens.pos.x > p.x ? 1 : -1), D = d * (lens.pos.z > p.z ? 1 : -1);
    wire(p + y + U - D, p + y + U + D, strip, .68f);
    wire(p + y + U + D, p + y - U + D, strip, 1.34f);
    if (q.z > 360 && t < 40)
      continue;
    if (q.z > 154 && q.z < 335 && t > 22) {
      V dusk = mix(ice, peach, dawn) * (.5f * height * v);
      for (int j = 0; j < 7; j++) {
        V o = p + D * 1.02f + y * ((j + 1) * .126f);
        wire(o - a, o + a, dusk, .24f + .79f * hash(i, j));
      }
    }
    wire(p + U + D, p + y + U + D, strip, .68f);
    if (k > .74f) {
      V peak = p + y + up * (6 * height * (1 - flat));
      wire(p + y, peak, cream, v * .7f);
      lightAt(peak, .24f, strip * 4);
    }
    if (q.z > 230 || height < .08f || H < 1.5f)
      continue;
    if (k > .59f) {
      box(p + y, a * .73f, d * .73f, up * (.67f * height), wall, top * .8f);
      if (m > .64f)
        box(p + y + up * (1.1f * height), a * .46f, d * .46f,
            up * (.65f * height), wall, top);
    }
    for (int side = 0; side < 2; side++) {
      V e = p + (side ? U : D) * 1.004f, A = side ? d : a;
      V co = mix(strip, white * height * v, .23f);
      wire(e - A + y * .954f, e + A + y * .954f, co, 1.5f);
      wire(e - A + y * .901f, e + A + y * .901f, co, .54f);
      V front = e - A * .886f, back = e + A * .886f;
      V fac = wall * .73f + co * .066f;
      if (q.z < 138 && k > .28f) {
        panel(e + y * .5f, A * .856f, y * .41f, fac);
        float u = fract(t * .23f + m);
        wire(front + y * u, back + y * u, co, .38f);
      }
      if (q.z > 164)
        continue;
      if (k > .46f) {
        for (int n = -5; n <= 5; n++) {
          V rail = e + A * (n * .17f);
          float length = .46f + .32f * hash(i, n);
          wire(rail, rail + y * .86f, strip, .39f);
          wire(rail + y * length, rail + y * .86f, strip, .61f);
          if (n % 3 == 0)
            wire(rail + y * .68f, rail + y * .82f, cream, .46f);
        }
      }
      int floors = int(fminf(35, H / 1.32f)) + 1;
      if (reflecting)
        floors = floors / 2 + 1;
      for (int j = 1; j < floors; j++) {
        V level = e + y * (.884f * j / floors);
        float tint = hash(i * 15 + j, side);
        if (k < .48f || j % 5 == 0)
          wire(level - A, level + A, co, tint * .65f);
        if (q.z < 92 || tint > .55f) {
          int count = b.terrace ? 4 : 7;
          for (int n = 0; n < count; n++) {
            float shade = hash(n * 125 + j, i);
            if (shade < .48f)
              continue;
            V point = level + A * ((n + .2f) * 1.86f / count - .92f);
            wire(point, point + A * (1.03f / count),
                 mix(strip, cream * v, sq(shade)), .75f * shade + ghost);
          }
        }
      }
    }
  }
}
// Interlayers on the approach. Long arcs are the gold bonding wires at
// the perimeter of the die. Each relay is phase-shifted down the avenue.
void gantry() {
  float lit = window(t, 6.42, 8.47, 14, 18.1);
  if (lit < .001f)
    return;
  for (int j = 0; j <= 26; j++) {
    float z = 238 - j * 2.83f;
    V center = {street(z), 0, z};
    float gain = (.5f + .5f * sq(sinf(j * .23f - 2 * t))) * lit;
    V col = mix(ice, peach, .5f + .5f * cosf(j * .207f - .97f * t));
    for (int m = 0; m < 2; m++) {
      V prev{};
      for (int k = 0; k <= 48; k++) {
        float a = k * pi / 48.f;
        V v = center + X * (cosf(a) * (19.2f + m * 2)) +
              up * (sinf(a) * (16 + sin(j * .31f) * 4 + m * 1.44f));
        if (k) {
          if (m == 1 && j % 4 == 0)
            face(prev, v, v + up * .5f, prev + up * .5f, col * (.13f * lit));
          wire(prev, v, col, gain * (m ? .45f : 1.17f));
        }
        if ((k + j) % 9 == 0)
          lightAt(v, .147f, col * gain * 3);
        prev = v;
      }
    }
  }
}
void paths() {
  float f = window(t, 5.4, 8.8, 36, 44);
  if (!f)
    return;
  for (int s = -1; s <= 1; s += 2)
    for (int j = 0; j < 11; j++) {
      V prev{};
      for (int i = 0; i <= 202; i++) {
        float z = 330 - i * 1.84f;
        float d = 10.4f + .62f * j + 6.62f * window(z, 8, 42, 115, 167);
        V q = {street(z) + d * s, .062f, z};
        float wave = sq(sinf(t * 2.58f + .094f * z + .61f * j));
        if (i)
          wire(prev, q, j % 4 == 0 ? peach : (s == 1 ? ice : iris),
               f * (.084f + .57f * wave));
        if (i % 8 == 0 && j == 3) {
          wire(q, q + up * .78f, white, .42f * f);
          lightAt(q + up * .78f, .16f, peach * f * 2.6f);
        }
        prev = q;
      }
    }
}
void guideLight() {
  float gain = window(t, 6.45, 8.48, 16, 18.45);
  if (!gain)
    return;
  V p = guide(t);
  RNG r{55245};
  for (int i = 0; i < 43; i++) {
    float a = tau * r(), dv = r() * 2 + 1;
    V col = mix(cream, i % 3 ? gold : ice, r());
    V last = p;
    for (int j = 1; j <= 88; j++) {
      float lag = j * .014f;
      V q = guide(t - lag) +
            V{cosf(a + 3 * lag), sinf(a + 3 * lag), 0} * (dv * lag);
      wire(last, q, col,
           gain * (.35f + .26f * (i % 7 == 0)) * sq(1 - lag * .78f));
      last = q;
    }
  }
  lightAt(p, 1.27f, cream * gain * 3.2f);
  lightAt(p, 3.3f, gold * gain * .85f);
  V q = lens.screen(p);
  if (q.z > 0 && q.x > 1 && q.y > 1 && q.x < 1919 && q.y < 1079 &&
      depth[int(q.y * px) * W + int(q.x * px)] * q.z < px * 1.02f) {
    star(q, 68, cream * gain, 1.3f * t);
    spark(q, 223, peach * (gain * .17f));
  }
}
void reflectScene() {
  lens.pos = mirror(lens.pos);
  lens.fwd = mirror(lens.fwd);
  lens.down = mirror(lens.down);
  lens.side = mirror(lens.side);
}
void polish() {
  // Fresnel floor with a continuous image of the sky and the moving bird.
  for (int j = 0; j < H; j++) {
    V dir = lens.fwd + lens.down * ((j / px - 540) / lens.f);
    for (int i = 0; i < W; i++) {
      int n = j * W + i;
      V ray = dir + lens.side * ((i / px - 960) / lens.f);
      if (ray.y >= -.0001f)
        continue;
      V p = lens.pos + ray * (-lens.pos.y / ray.y);
      float br = 1 / (1 + .000036f * sq(p.z - lens.pos.z));
      float etch = fres(mod1(p.x * .2f), .021f) + fres(mod1(p.z * .15f), .012f);
      float v = window(t, 8.1, 10, 24, 27);
      float strip = sq(fres(p.x - street(p.z), 22));
      float gl = br * (.09f + .46f * strip) + .14f;
      V tint = mix(V{.006, .011, .037}, V{.046, .029, .062}, dawn) +
               ice * (.024f * etch * br);
      float fade = ease(40, 46.45, t);
      V base = light[0].m[n];
      V out = mix(tint, base * V{.84, .9, 1}, gl * v);
      // Polished interconnect lanes under the glass.
      if (t > 23 && t < 45) {
        float l = fminf(mod1(p.x / 11.74f), mod1(p.z / 11.74f));
        float w = .24f + .76f * sq(cosf(.21f * p.x - .09f * p.z + 1.54f * t));
        out += mix(ice, peach, dawn) *
               (w * fres(l, .020f) * .52f * window(t, 23, 29, 38, 44));
      }
      out = mix(out, base, ease(.19f, .007f, -ray.y) * ease(23, 27, t));
      if (fade > 0) {
        V m = emblem(p.x, p.z);
        float fold = 1 - ease(.80f, .96f, m.x);
        V substrate =
            mix(V{.069, .108, .222}, V{.78, .94, 1.28}, ease(43.4, 48.7, t));
        float reveal = sat((p.x + 301) / 621);
        float light = ease(reveal - .04f, reveal + .04f, arcTime(t));
        out =
            mix(out, mix(substrate, m * m * (.58f + light * .42f), fold * fade),
                fade);
      }
      light[0].m[n] = mix(base, out, city * ease(.0, .09, -ray.y));
    }
  }
  memset(depth, 0, W * H * sizeof(float));
}

// Gold motes lifted off the windows. The screen-space streak is a lens
// reflection. It switches off when the sun goes behind the skyline.
void pollen() {
  float level = window(t, 7.7, 11, 40.5, 44.8);
  if (!level)
    return;
  RNG g{177734};
  for (int i = 0; i < 9600; i++) {
    V p = {g.n() * 290, fract(g() + .016f * t) * 158, g.n() * 332 + 46};
    p += X * (3.7f * sinf(.56f * t + 3 * p.z)) +
         Z * (2.28f * cosf(.73f * t + i));
    float r = g(), blink = .14f + .86f * sq(cosf(g() * 16 + t * 1.6f));
    if (lens.view(p).z > 2)
      lightAt(p, .022f + .17f * r,
              mix(ice, cream, dawn * .66f + .34f * r) * (blink * level * 1.28f),
              .42f, 6);
  }
  V q = lens.view(lens.pos + sunAxis);
  if (q.z > .42f && dawn > .4f) {
    V p = lens.project(q);
    float visible =
        window(p.x, -260, 190, 1760, 2200) * window(p.y, -140, 180, 930, 1120);
    V dir = V{960, 540, 0} - p;
    for (int j = 0; j < 5; j++) {
      V pos = p + dir * (.73f + .273f * j);
      float w = 1 + hash(j, 29);
      spark(pos, 15 * w * w, (j % 2 ? peach : ice) * (.034f * level * visible),
            .89f);
    }
    spark(p, 427, peach * (.17f * visible * level));
  }
}
