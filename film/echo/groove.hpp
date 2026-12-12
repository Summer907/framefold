#pragma once
#include "space.hpp"
// The stylus runs at radius 210. Wide metal bands, radial vias and groove
// highlights remain readable across the 30x change in distance.
constexpr int N = 3072;
Layer record[6];
void artwork() {
  if (record[0].m)
    return;
  for (int i = 0; i < 6; i++)
    record[i].init(N >> i, N >> i);
  for (int j = 0; j < N; j++)
    for (int i = 0; i < N; i++) {
      float x = (i - N * .5f) * .2f, z = (j - N * .5f) * .2f,
            r = sqrtf(x * x + z * z);
      float a = atan2f(z, x) / tau + .5f;
      V c{.016, .014, .037};
      float n = hash(i, j);
      if (r > 84) {
        float k = (r + fract(a * 8) * .12f);
        int channel = int(k / 23);
        float s = fract(k / 23);
        float lines = .67f + .26f * cosf(8.12f * k) + .24f * n;
        c = V{.018, .021, .056} * (lines * (.75f + .45f * hash(channel, 13)));
        float band = fabsf(fract(r * .129f) - .5f);
        if (band < .056)
          c += V{.019, .021, .034};
        if (s < .03)
          c = c * 1.7f;
        if (s < .008)
          c += cream * .073f;
        int rep = 24 + channel * 8;
        float j0 = a * rep;
        float u = fract(j0), h = hash(int(j0), channel);
        float dist = fabsf(
            u - .5f + (.19f * ease(.3f, .49f, s) - .19f * ease(.6f, .79f, s)));
        float m = fabsf(fract(dist * 19) - .5f);
        if (dist < .205 && m < .147 && s > .08 && s < .91 && h > .13f)
          c += mix(cyan, cream, h) * (.035f + .18f * h * h);
        if (s > .87f && s < .952f && u < .8f && fract(u * 24) < .63f)
          c += cream * (.022f + h * .069f);
        if (fabsf(r - 210) < 11)
          c = V{.007, .012, .028} * (.76f + lines * .53f);
        if (fabsf(r - 210) < .38f || fabsf(fabsf(r - 210) - 10) < .39)
          c += gold * .84f;
        if (fabsf(r - 210) < 9.2f && fract(r * .61) < .105f)
          c += cyan * .089f;
        if (r < 88 || r > 294)
          c = V{.01, .009, .022} * (.6f + n * .23f);
        if (r > 296.8 || fabsf(r - 86) < .42)
          c = cream * .45f;
        if (r > 298.6)
          c = dark;
      } else {
        c = V{.94, .088, .039} * (.86f + .18f * n);
        if (r > 78 || r < 16)
          c = V{.968, .68, .32};
        if (r > 80 || fabsf(r - 74) < .57 || fabsf(r - 19) < .58)
          c = V{.32, .034, .013};
        float f = fract(21 * a);
        float petal = 48 + 17 * cosf(11 * a * tau);
        if (fabsf(r - petal) < 1 ||
            fabsf(r - 48 - 16 * cosf(11 * a * tau + .54)) < 1 ||
            fabsf(r - 48 - 16 * cosf(11 * a * tau + 1.08)) < 1)
          c = porcelain;
        if (r > 68 && r < 72 && f < .11)
          c = dark;
      }
      record[0].m[j * N + i] = c;
    }
  for (int i = 1; i < 6; i++)
    record[i].down(record[i - 1]);
}
V sky(float y, float x) {
  float edge = expf(-fabsf(y) * 5.8f);
  float off = cosf(x * 2.3f + .7f * t) * .5f + .5f;
  return V{.0012, .002, .012} +
         mix(V{.003, .059, .16}, V{.145, .016, .058}, off) * edge;
}
void floorPass() {
  artwork();
  float spin = label ? tau * t / 8.f
                     : 1.28f * (ramp(t - .8, 2.6) - ramp(t - 3.4f, 1.7f)) +
                           .63f * ease(38.4, 44, t);
  Rotation rot(spin);
  float inv = 1 / (lens.f * px);
  V du = lens.side * inv;
  float glare = label ? sinf(tau * t / 8) : sinf(.96f * t);
  V axis = polar(.87f + .25f * glare - .23f * night);
  V pivot{342, 0, -156},
      arm = Rotation(.76f * (1 - ease(.68f, 2.96f, t))).y(V{-128, 0, 162});
  float armInv = 1 / dp(arm, arm);
  V skyTone = V{.012, .016, .054};
  for (int j = 0; j < H; j++) {
    V ray = lens.fwd + lens.down * ((j - H * .5f) * inv) - du * (W * .5f);
    for (int i = 0; i < W; i++) {
      int id = j * W + i;
      V dir = ray + du * i;
      float z = -lens.pos.y / dir.y;
      V p = lens.pos + dir * z;
      float rr = dp(p, p);
      depth[id] = 0;
      V c;
      if (z > 0 && rr < 90000) {
        depth[id] = px / z;
        float r = sqrtf(rr) + .002f;
        V u = rot.y(p);
        float pix = z * inv * 5;
        int level = pix > 12    ? 4
                    : pix > 6   ? 3
                    : pix > 3   ? 2
                    : pix > 1.5 ? 1
                                : 0;
        float factor = 5.f / (1 << level);
        c = record[level].sample((307.2f + u.x) * factor,
                                 (307.2f + u.z) * factor);
        float b = dp(axis, p) / r, ang = 1 - fabsf(b);
        float g = 1 / (1 + sq(ang * 23));
        float other = 1 / (1 + sq((ang - .76f) * 11));
        float ir = .5f + .5f * cosf((r * .036f + b * 11 + glare * .8f));
        V sheen = mix(V{.31, .058, .13}, V{.016, .28, .35}, ir);
        c += ((sheen + V{.05, .03, .041}) * (.46f * g) +
              V{.12, .08, .25} * (other * .42f)) *
             (r > 83 ? 1 : .19f);
        c += V{.36, .35, .32} * ((1.f / (1 + sq(ang * 430))) * .61f);
        if (r > 83)
          c = c * (.84f + .12f * cosf(r * 5.96f) + .06f * glare);
        if (night > 0) {
          V deep = c * (.045f + .094f * g) + V{.001, .002, .009};
          float haze = sat((z - 80) / 450);
          float q = fabsf(r - 210);
          if (q < 14) {
            float amp = 1 / (1 + sq(q * .69f));
            deep += mix(pink, cyan, sat((r - 198) / 22)) * (.025f + .29f * amp);
            if (q < .18f || fabsf(q - 10) < .23f)
              deep += cream * .29f;
          }
          if (r < 81)
            deep = V{.004, .009, .023} + (deep * .08f);
          c = mix(c, mix(deep, skyTone, haze), night);
        }
      } else {
        float vignette =
            sq((float(i) / W - .56f) * 1.43f) + sq(float(j) / H - .5f);
        float shadow =
            z > 0 ? ease(360, 298, sqrtf(sq(p.x - 6) + sq(p.z - 13))) : 0;
        V paper =
            V{.968, .89, .777} * (1 - .065f * vignette - .17f * shadow -
                                  .18f * shadow * shadow * shadow * shadow);
        c = night > 0 ? mix(paper, sky(dir.y, dir.x + .48f * dir.z), night)
                      : paper;
      }
      if (!label && t < 6 && z > 0) {
        V delta = p - pivot;
        float f = dp(delta, arm) * armInv;
        float blur = mag(delta - arm * span(-.3f, 1.08f, f));
        float shadow = ease(21, 3, blur) + ease(59, 35, mag(delta)) +
                       .4f * ease(40, 18, mag(delta - arm));
        c = c * (1 - .26f * shadow);
      }
      light[0].m[id] = c;
    }
  }
}
// Machine-turned pivot and cartridge. The horizontal arm has a lift at the
// pivot, an offset headshell and a ruby stylus.
void spool(V base, float radius, float height, V paint, V top, int n = 80) {
  V center = base + up * height;
  for (int i = 0; i < n; i++) {
    float a = i * tau / n;
    V p = polar(a) * radius, q = polar(a + tau / n) * radius;
    float b = cosf(a * 2 + .3f);
    float shine = .16f + .34f * sq(b) + .48f * sq(sq(sq(b)));
    face(base + p, base + q, center + q, center + p, paint * shine);
    face(center, center + p, center + q, center, top * (.8f + .2f * shine));
  }
}
void tonearm() {
  if (label || t > 6.2)
    return;
  V pivot{338, 0, -162};
  V steel{.39, .443, .49}, black{.024, .025, .041}, brass{.86, .51, .15};
  spool(pivot, 46, 8, black, black);
  spool(pivot + up * 8, 41, 10, steel, steel);
  spool(pivot + up * 18, 36, 9, black, black);
  spool(pivot + up * 27, 25, 12, brass, brass);
  spool(pivot + up * 39, 23, 3, black, steel);
  float s = ease(.68f, 2.96f, t);
  float lift = 1 - ease(2.91f, 3.38f, t);
  V tip =
      Rotation(mix(.76f, 0, s)).y(V{-128, 0, 162}) + pivot + up * (lift * 15);
  V axis = unit(V{tip.x - pivot.x, 0, tip.z - pivot.z}), side = rightOf(axis);
  V back = pivot + up * 48, front = tip + up * 27;
  auto tube = [&](V a, V b, float rad, V tone) {
    for (int j = 0; j < 20; j++) {
      float u = tau * j / 20;
      V v = side * (rad * cosf(u)) + up * (rad * sinf(u));
      V w = side * (rad * cosf(u + tau / 20)) + up * (rad * sinf(u + tau / 20));
      face(a + v, b + v, b + w, a + w,
           tone * (.115f + 1.25f * sq(sq(cosf(u - .99f)))));
    }
  };
  tube(back - axis * 64, front, 6.4f, steel);
  tube(back - axis * 68, back - axis * 27, 17, black);
  tube(back - axis * 39, back - axis * 35, 18, brass);
  tube(back - axis * 17, back + axis * 25, 13, black);
  tube(back + axis * 24, back + axis * 30, 12, brass);
  spool(back, 15, 13, steel, brass);
  spool(back + up * 13, 7, 1, black, black);
  tube(front - axis * 38, front, 9, black);
  for (int i = 0; i < 4; i++)
    tube(front - axis * (27 + 3 * i), front - axis * (26 + 3 * i), 9.1f, brass);
  box(front - axis * 5, axis * 23, side * 12, up * 6, black, black * 1.5f);
  box(front - up * 11, axis * 14, side * 10, up * 6, brass * .57f, tangerine);
  for (int k = -1; k <= 1; k += 2) {
    for (int n = 0; n < 10; n++) {
      box(front + side * (k * 10.08f) + axis * (n * 2.61f - 12) - up * 12,
          axis * .48f, side * .27f, up * 4, brass, cream);
    }
    for (int n = 0; n < 4; n++) {
      box(front + side * (k * 12.1f) - up * (n * 1.8f), axis * 21, side * .17f,
          up * .21f, steel * .42f, brass * .44f);
    }
  }
  box(front + axis * 14.01f - up * 11.8f, axis * .2f, side * 9, up * 3.5f,
      black, steel);
  for (int n = -4; n <= 4; n++)
    box(front + axis * 14.29f - up * 11.8f + side * (n * 1.75f), axis * .1f,
        side * .32f, up * (1 + sinf(n * 1.67f) + .6f), gold, black);
  for (int n = 0; n < 3; n++)
    box(front + axis * 18.2f + up * (n * 2.4f - 2), axis * .16f, side * 10,
        up * .24f, steel, black);

  box(front + up * 6 + axis * 2, axis * 15, side * 8, up * 1, tangerine,
      V{.9, .107, .052});
  tube(tip, front - axis * 7 - up * 15, .9f, brass);
  spool(tip, 1.25f, 1.7f, pink, tangerine, 16);
  for (int i = -1; i <= 1; i += 2)
    spool(front + axis * 9 + side * (i * 9) + up * 6, 1.9f, 1.5f, steel, cream,
          15);
}
void develop() {
  // Diffusion is applied before the display curve, with a threshold so
  // the light paper at either end never becomes a full-frame flare.
  for (int i = 1; i <= 7; i++)
    light[i].down(light[i - 1]);
  for (int i = 6; i >= 1; i--)
    light[i].blend(light[i + 1], .78f);
  static unsigned char curve[65536];
  static bool loaded = false;
  if (!loaded) {
    for (int i = 0; i < 65536; i++) {
      float x = i / 4096.f;
      float y = x <= .57f ? x : .57f + .43f * (1 - expf(-2.72f * (x - .57f)));
      curve[i] = 255.99f * sqrtf(y);
    }
    loaded = true;
  }
  RNG rng{8117};
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int id = j * W + i;
      V c = light[0].m[id];
      V sum = light[1].sample(.5f * i, .5f * j);
      c += sum * (.008f + .228f * night);
      float n = (rng() - .5f) * (32 - 25 * night);
      auto channel = [&](float v) {
        return curve[int(fminf(65535, fmaxf(v * 4096 + n, 0)))];
      };
      rgb[3 * id] = channel(c.x);
      rgb[3 * id + 1] = channel(c.y);
      rgb[3 * id + 2] = channel(c.z);
    }
  if (!label)
    credit::draw(rgb, W, t - 41.2f, true, true);
  fwrite(rgb, 3, W * H, stdout);
}
