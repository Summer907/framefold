#pragma once
// Exposure stage in the same XY plane as the chip. A local periodic die map
// carries the linework. The broad bands of colour travel with the light, not
// with the mask.
V filmColor(float u) {
  static V spectrum[] = {
      {.014, .047, .079}, {.021, .23, .37}, {.013, .36, .44},
      {.045, .16, .53},   {.36, .08, .42},  {.71, .17, .075},
      {.91, .52, .095},   {.066, .23, .23}, {.014, .047, .079}};
  u = fract(u) * 8;
  return mix(spectrum[int(u)], spectrum[int(u) + 1], fract(u));
}
V wafer(V p, float phase, float scan, float fireUp, float magnify) {
  float x = p.x, y = p.y, r2 = x * x + y * y;
  float a = x * 13.5f + .5f, b = y * 13.5f + .5f;
  float dx = fract(a) * 2 - 1, dy = fract(b) * 2 - 1;
  float d = fmaxf(fabsf(dx), fabsf(dy));
  float seed = hash(int(a + 20), int(b + 20));
  float tilt = .39f * sinf(phase);
  float stripes =
      .67f * x + .9f * y + tilt * (x - y) + .25f * r2 + .28f * phase;
  V color = filmColor(.56f * stripes + .18f * x + .037f * seed);
  float glimmer = glint(14 * (x * .6f + y * .37f - tilt));
  float line = glint((y - .18f * sinf(phase)) * 41);
  float w = glint((x - scan) * 90);
  V details = art[0].lookup(dx, dy, magnify > 2 ? 2 : 4);
  float rim = ease(.95f, .995f, d);
  float reflection = glint((x + y * .6f + tilt - .12f) * 9);
  float reflectance = .32f + details.x + details.y * .4f;
  V c = color * (.37f + 1.3f * seed) * reflectance *
        (.16f + .48f * glimmer + .46f * reflection + .26f * line);
  c += frost * (.06f * details.z + .032f * reflection + .041f * line);
  c = c * (1 - .91f * rim);
  c += mix(frost, white, seed) * (.165f * glint((d - .923f) * 31));
  float flash = glint((sqrtf(r2) - fireUp * 1.18f) * 51) * fireUp;
  c += fire * ((w * .49f + 1.5f * flash) * (.15f + 1.5f * details.x));
  c += sunlight * (w * glimmer * .68f + .46f * flash);
  return c * V{.73, .67, .77};
}
void table(const Lens &cam, float phase, float scan, float fireUp,
           float opacity) {
  float rr = cam.size;
  for (int j = 0; j < H; j++) {
    V pos = cam.world(0, j / px),
      step = V{cam.c, -cam.s, 0} * (1 / (cam.size * px));
    for (int i = 0; i < W; i++, pos += step) {
      float x = (i / px - cam.x) / rr, y = (j / px - cam.y) / (rr * cam.a);
      float r = sqrtf(sq(x) + sq(y));
      V c{};
      if (r < .998f) {
        c = wafer(pos, phase, scan, fireUp, rr / 820);
        if (r > .973f)
          c = c * ease(.999f, .973f, r) +
              frost * (glint((r - .988f) * 800) * .67f);
      } else {
        if (fabsf(x) > 1.23f || y < -1.18f)
          continue;
        float ring = fmaxf(0, y - sqrtf(fmaxf(0, 1 - x * x)));
        float y2 = y - .056f, base = sqrtf(x * x + y2 * y2);
        float side = glint((x - .64f) * 18) + glint((x + .32f) * 39);
        if (base < 1 && r >= .998f && ring < .066f) {
          c = (slate + V{.43, .64, .8} * side) *
              (.19f + .94f * glint((ring - .014f) * 293));
        } else if (base < 1.126f) {
          float l = fract(base * 94);
          c = deep * (.14f + .77f * l);
          if (base < 1.025f || base > 1.114f)
            c = V{.01, .024, .032};
          c += lagoon * (.76f * glint((base - 1.102f) * 570) +
                         .74f * glint((base - 1.014f) * 776));
          c += sunlight * (.72f * glint((base - 1.064f) * 599));
          if (base > 1.067f && base < 1.091f && fract(67 * x) < .22f)
            c += frost * .27f;
        } else if (y2 > 0 && hypotf(x, y2 - .19f) < 1.126f) {
          float v = (y2 - sqrtf(fmaxf(0, sq(1.126f) - sq(x)))) / .19f;
          c = V{.09, .16, .23} * (.1f + side + .46f * glint((v - .27f) * 22) +
                                  .21f * glint((v - .1f) * 44));
          c += lagoon * (.38f * glint((v - .56f) * 32));
        } else if (base < 1.26f)
          c = lagoon * (.21f * glint((base - 1.17f) * 611));
      }
      light[0].m[j * W + i] = c * opacity;
    }
  }
}
// A turned barrel with distinct, progressively narrower groups of lenses.
void barrel(float x0, float y0, float radius, float height, float t, int kind) {
  float slope = .234f;
  int x1 = fmaxf(0, (x0 - radius) * px), x2 = fminf(W, (x0 + radius) * px + 1);
  int y1 = fmaxf(0, (y0 - radius * slope - height) * px),
      y2 = fminf(H, (y0 + radius * slope) * px + 1);
  for (int i = x1; i < x2; i++) {
    float x = (i / px - x0) / radius;
    float h = sqrtf(fmaxf(0, 1 - x * x));
    float side = glint((x + .46f + .13f * sinf(t)) * 17) +
                 .44f * glint((x - .42f + .12f * cosf(.61f * t)) * 8);
    side += .9f * glint((x + .81f) * 43) + .67f * glint((x - .9f) * 29);
    float groove = fract(49 * asinf(sat(.5f * x + .5f)) + .19f * t);
    for (int j = y1; j < y2; j++) {
      float y = (j / px - y0);
      float p = (y - radius * h * slope) / height + 1;
      if (p < 0 || p > 1)
        continue;
      V c = V{.18, .29, .39} *
            ((.07f + .93f * side) * (kind == 0 ? 1.18f : .55f));
      if (kind != 0 && p > .15f && p < .65f)
        c = c * (.29f + .68f * groove);
      if (kind == 1)
        c += fire * (.35f * glint(24 * (p - .75f)));
      if (kind == 2)
        c += frost * (.64f * glint(21 * (p - .68f)));
      if (p < .086f || p > .91f)
        c += V{.81, .92, 1} * (.15f + side) * .62f;
      if (p > .82f && p < .88f)
        c = c * .18f;
      light[0].m[j * W + i] = c;
    }
  }
}
void lithography(float t) {
  prepare();
  float open = ease(12, 16.58f, t), lift = ease(19.4f, 22.7f, t);
  float far = ease(21, 26, t), power = ease(13.8f, 16, t) * ease(22, 20.5f, t);
  float roll = -.54f + .42f * (t - 14) - 1.09f * lift;
  float radius = 742 + 2250 * sq(1 - open) + 235 * lift - 425 * far;
  float cx = 960 + 124 * cosf(.76f * t) * (1 - lift);
  float cy = 690 - 250 * (1 - open) + 106 * lift + 342 * far;
  float phase = t - 14;
  float scan = .49f * sinf(1.72f * t) * power;
  Lens cam(cx, cy, radius, roll,
           .36f + .23f * (1 - open) + .056f * sinf(.99f * t));
  table(cam, phase, scan, ease(19.6, 23.8, t), ease(26.1f, 24.1f, t));
  float height = -481 + 699 * open - 711 * lift;
  V spot = cam.screen(scan, 0, 0);
  V start = {cx + scan * 240, height + 47, 0};
  float strength = power * (.89f + .11f * cosf(t * 32));
  // Rays converge to a fine slit on the wafer.
  if (strength > .001f) {
    RNG rng{78333};
    for (int i = 0; i < 965; i++) {
      float u = rng(), q = rng(), v = rng();
      V a = start + V{(u - .5f) * 366, 11 * q - 33, 0};
      V b = spot + V{(u - .5f) * 155 + (q - .5f) * 9, 3 * v, 0};
      V c = mix(frost, fire, sat(1.26f - 2.18f * fabsf(u - .5f))) *
            (.062f + .183f * sq(v));
      line(a, b, c * strength);
      float z = fract(1.57f * t + v);
      if (i % 3 == 0)
        spark(mix(a, b, z), 2.9f * q, c * (2 * strength));
    }
    for (int i = 0; i < 2900; i++) {
      float q = rng(), l = rng(), s = rng();
      float a = fract(q + t * (.46f + s));
      V p = spot + V{(l - .5f) * (118 + 610 * a), -400 * a * (1 - a) * s, 0};
      spark(p, .51f + s * 2.4f,
            mix(sunlight, fire, l) * (strength * (1 - a) * s * 1.4f));
    }
    spark(spot, 457, fire * (strength * .245f));
    spark(spot, 136, cream * (2.25f * strength));
    star(spot, 276, white * (strength * 1.2f), -.09f);
    for (int k = 0; k < 9; k++)
      line(spot + V{-599, float(k - 4), 0}, spot + V{599, float(k - 4), 0},
           fire * (strength * .33f * glint(k - 4)));
  }
  if (height > -280) {
    constexpr int bands[] = {3, 1, 2, 0, 3, 1, 0, 2};
    for (int i = 0; i < 8; i++) {
      float w = 189 + 31 * i + 11 * (i % 3);
      barrel(start.x, height - 58 * i, w, 72, t, bands[i]);
    }
    spark(start, 326, lagoon * (power * .23f));
    spark(start, 74, cream * (power * 1.1f));
  }
  lightDust(t, .44f * ease(26, 23, t));
  spark(origin, 1890, deep * (.046f * ease(26, 24, t)));
  float fade = ease(12.83f, 12, t);
  spark(origin, 3310, white * (22 * sq(fade)));
}
