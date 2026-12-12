#pragma once
// A diamond-cubic lattice of two interleaved FCC sublattices. Each site on the
// first lattice has four nearest neighbours on the second one.
const V deep{.009, .074, .14}, lagoon{.016, .44, .64}, frost{.37, .87, 1},
    fire{1, .182, .026}, sunlight{1, .69, .25};
const V origin{960, 540, 0};
float length(V p) { return sqrtf(p.x * p.x + p.y * p.y + p.z * p.z); }
float *zbuffer;
void aperture(float focus) {
  for (int i = 1; i <= 5; i++)
    light[i].down(light[i - 1]);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int k = j * W + i;
      float depth = zbuffer[k];
      if (!depth)
        continue;
      float error = fabsf(focus - depth) / depth;
      float blur = sat((error - .19f) * 1.67f);
      if (blur <= 0)
        continue;
      float radius = .52f + blur * 3.71f;
      int level = fmaxf(1, int(radius));
      float s = 1.f / (1 << level);
      V a = light[level].sample((i + .5f) * s - .5f, (j + .5f) * s - .5f);
      V b = light[level + 1].sample((i + .5f) * s * .5f - .5f,
                                    (j + .5f) * s * .5f - .5f);
      light[0].m[k] =
          mix(light[0].m[k], mix(a, b, sat(radius - level)), sat(blur * 3.1f));
    }
}
V project(V p) { return {960 + 1220 * p.x / p.z, 540 + 1220 * p.y / p.z, p.z}; }
void atom(V pos, float hot, float exposure) {
  float r = .271f;
  V q = project(pos);
  float size = r * 1220 / q.z;
  int x0 = fmaxf(0, (q.x - size) * px), x1 = fminf(W, (q.x + size) * px + 1);
  int y0 = fmaxf(0, (q.y - size) * px), y1 = fminf(H, (q.y + size) * px + 1);
  for (int j = y0; j < y1; j++)
    for (int i = x0; i < x1; i++) {
      int k = j * W + i;
      float x = (i / px - q.x) / size, y = (j / px - q.y) / size,
            dd = x * x + y * y;
      if (dd >= 1)
        continue;
      float z = sqrtf(1 - dd), depth = q.z - r * z;
      if (zbuffer[k] && depth >= zbuffer[k])
        continue;
      zbuffer[k] = depth;
      float v = y - .43f * x, rim = 1 - z;
      float key = glint((v + .57f) * 26) * ease(.37, .11, x);
      float fill = glint((v - .52f) * 18) * ease(-.41, .25, x);
      float glimmer = glint((z - .29f) * 21);
      float pearl = glint((z - .75f) * 47) * ease(-.1f, .5f, y + .23f * x);
      float top = glint((sq(x + .36f) + sq(y + .63f)) * 144);
      V tint = mix(V{.002, .31, .66}, V{1, .095, .008}, hot);
      V c = tint * (.026f + .19f * sq(v) + .5f * sq(rim));
      c += mix(frost, cream, hot) *
           (.24f * glimmer + .23f * pearl + .84f * fill);
      c += V{.8, .94, 1} * (1.85f * key + 3.5f * top);
      c += V{.14, .57, .76} *
           (.24f * glint((v + .26f) * 14) * ease(.22f, -.78f, x));
      c += mix(frost, cream, hot) *
           (.77f * sq(sq(rim)) +
            .81f * glint((sq(x - .25f) + sq(y - .42f)) * 141));
      c += tint * ((.026f + 3.7f * hot) * glint((x * x + y * y) * 8.5f));
      c += white * ((.045f + hot * 6.2f) * glint((x * x + y * y) * 47));
      light[0].m[k] = c * exposure;
    }
}
void connection(V a, V b, float pulse, float exposure) {
  V p = project(a), q = project(b);
  float size = 37.f / fminf(p.z, q.z);
  int x0 = fmaxf(0, (fminf(p.x, q.x) - size) * px),
      x1 = fminf(W, (fmaxf(p.x, q.x) + size) * px + 1);
  int y0 = fmaxf(0, (fminf(p.y, q.y) - size) * px),
      y1 = fminf(H, (fmaxf(p.y, q.y) + size) * px + 1);
  if (x0 >= x1 || y0 >= y1)
    return;
  float dx = q.x - p.x, dy = q.y - p.y, len = sqrtf(dx * dx + dy * dy + .0001f);
  float inv = 1 / len;
  dx *= inv;
  dy *= inv;
  for (int j = y0; j < y1; j++) {
    float dv = j / px - p.y;
    float sl = (dv * dy + (x0 / px - p.x) * dx) * inv,
          offset = dv * dx - (x0 / px - p.x) * dy;
    for (int i = x0; i < x1; i++, sl += dx / px * inv, offset -= dy / px) {
      if (sl < .001f || sl > .999f || fabsf(offset) > size)
        continue;
      int k = j * W + i;
      float depth = p.z * q.z / mix(q.z, p.z, sl);
      float w = offset * (depth / 37);
      if (fabsf(w) > 1 || (zbuffer[k] && depth >= zbuffer[k]))
        continue;
      zbuffer[k] = depth;
      float t = sl * depth / q.z;
      float l = glint((t - pulse) * 5);
      V c = mix(deep, fire, l) * (.54f + .65f * sq(w)) +
            mix(frost, white, l) *
                (.47f * glint((w - .53f) * 10) + .26f * glint((w + .75f) * 19));
      c += mix(lagoon, cream, l) * ((.26f + 7 * l) * glint(w * 10));
      light[0].m[k] = c * exposure;
    }
  }
}
void lightDust(float t, float amount) {
  RNG rng{533894};
  for (int i = 0; i < 2550; i++) {
    float seed = rng(), q = rng(), d = rng(), x = rng(), y = rng();
    float r = .5f + 1.8f * sq(q) + (q > .95f ? 17 * sq(d) : 0);
    V p = {fract(x + t * .009f + .006f * sinf(t * 2 + q * 80)) * 1940 - 10,
           fract(y - d * t * .055f) * 1120 - 20, 0};
    V c = mix(frost, sunlight, seed) *
          ((.18f + .52f * sinf(t + seed * 60) * sinf(t + seed * 60)) * amount /
           (1 + .21f * r * r));
    spark(p, r, c, .7f);
  }
}
void lattice(float t) {
  if (!zbuffer)
    zbuffer = (float *)malloc(W * H * sizeof(float));
  memset(zbuffer, 0, W * H * sizeof(float));
  float age = t - 5;
  float dist = 1.17f + 3.97f * ease(4.88f, 8.67f, t) + 1.8f * ease(8, 12, t);
  Rotation ax(.24f + .47f * sinf(age * .64f)), ay(.19f + .48f * age),
      az(-.59f + .18f * age);
  V offset = {.34f * sinf(age), .44f * sinf(age * 1.31f), dist};
  auto rotate = [&](V p) { return az.z(ax.x(ay.y(p))) + offset; };
  auto visibility = [&](V p) {
    float sides = ease(.1f, .36f, hypotf(p.x, p.y) / p.z);
    float v = ease(fmaxf(.95f, dist * (.79f - .35f * sides)),
                   dist * .97f + .47f, p.z);
    return v * sq(ease(dist + 5.7f, dist + .18f, p.z)) * ease(5.29f, 6.56f, t);
  };
  float wave = (age - 1.76f) * 2.78f;
  for (int i = -10; i <= 10; i += 2)
    for (int j = -10; j <= 10; j += 2)
      for (int k = -10; k <= 10; k += 2) {
        if ((i + j + k) % 4)
          continue;
        V a = {float(i), float(j), float(k)};
        V p = rotate(a);
        float r = length(a);
        if (p.z < .37f || p.z > 14 || fabsf(p.x) > p.z + 3 ||
            fabsf(p.y) > .55f * p.z + 3)
          continue;
        auto flash = [&](float r) {
          return glint((r - wave) * 1.61f) + glint((r - wave + 6) * 1.38f);
        };
        float shade = r < .1f ? 1 : visibility(p);
        if (shade > .009f)
          atom(p, r < .1f ? 1 : sat(flash(r)), shade);
        for (int s = -1; s <= 1; s += 2)
          for (int h = -1; h <= 1; h += 2) {
            V b = a + V{float(s), float(h), float(s * h)};
            V q = rotate(b);
            float end = length(b);
            if (q.z < .88f || q.z > 14)
              continue;
            float f = visibility(q);
            if (f > .009f && s == 1 && h == 1)
              atom(q, sat(flash(end)), f);
            float v = (r < .1f) ? 1 : shade;
            if (fminf(f, v) < .018f)
              continue;
            float where = wave - (wave - r > 3 ? 6 : 0);
            float shift = (where - r) / (end - r + .0001f);
            connection(p, q, shift, sqrtf(v * f));
          }
      }
  aperture(dist);
  spark(origin, 1570, V{.002, .013, .034} * .41f);
  lightDust(t, .65f);
  V sun = project(offset);
  spark(sun, 315, fire * (.13f + .12f * cosf(t * 2)));
  float flash = ease(5.79f, 5, t) + ease(11.32f, 12, t);
  spark(origin, 3100, V{1, .84, .61} * (26 * sq(flash)));
  finish(.63f);
}
