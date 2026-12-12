// Tide • deterministic point and filament renderer. Units are metres, time is
// seconds.
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define PI 3.14159265f
#define TAU (2 * PI)
struct V {
  float x, y, z;
  V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
  V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
  V operator*(float f) const { return {x * f, y * f, z * f}; }
  void operator+=(V b) {
    x += b.x;
    y += b.y;
    z += b.z;
  }
};
const V honey{1, .48f, .146f}, gold{1, .68f, .31f}, ice{.17f, .65f, 1},
    mint{.20f, .89f, 1}, white{1, .98f, .9f};
float sq(float a) { return a * a; }
float mix(float a, float b, float t) { return a + (b - a) * t; }
V mix(V a, V b, float t) { return a + (b - a) * t; }
float sat(float f) { return f < 0 ? 0 : (f > 1 ? 1 : f); }
float sm(float x) {
  x = sat(x);
  return x * x * (3 - 2 * x);
}
float step(float a, float b, float f) { return sm((f - a) / (b - a)); }
uint32_t state = 13;
float R() {
  state ^= state << 13;
  state ^= state >> 17;
  state ^= state << 5;
  return (state >> 8) * 5.96046448e-8f;
}
float S() { return 2 * R() - 1; }
float N() { return (S() + S() + S()) * .72f; }
void rotate(float &x, float &y, float a) {
  float c = cosf(a), s = sinf(a), t = x * c - y * s;
  y = y * c + x * s;
  x = t;
}
int W, H;
float U, T;
V *buf;
unsigned char *rgb;
struct P {
  float x, y, z;
};
float zoom, roll, cr, sr, cam;
P proj(V p) {
  float z = cam - p.z;
  if (z < .15f)
    return {-1024, -1024, -1};
  float f = zoom / z;
  return {W * .5f + (cr * p.x - sr * p.y) * f,
          H * .5f - (sr * p.x + cr * p.y) * f, f};
}
inline void dot(float x, float y, V c) {
  if (x < 0 || x >= W - 1 || y < 0 || y >= H - 1)
    return;
  int i = (int)x, j = (int)y;
  x -= i;
  y -= j;
  V *p = buf + j * W + i;
  p[0] += c * ((1 - x) * (1 - y));
  p[1] += c * (x * (1 - y));
  p[W] += c * ((1 - x) * y);
  p[W + 1] += c * (x * y);
}
void orb(float x, float y, float r, V c) {
  if (r < 1.2f) {
    dot(x, y, c);
    return;
  }
  if (r > 90)
    r = 90;
  for (int j = (int)(y - r); j <= y + r; j++)
    if (j >= 0 && j < H)
      for (int i = (int)(x - r); i <= x + r; i++)
        if (i >= 0 && i < W) {
          float d = (sq(i - x) + sq(j - y)) / sq(r);
          if (d < 1)
            buf[j * W + i] += c * (sq(1 - d) * .86f);
        }
}
void streak(P a, P b, V c, float mult = 1) {
  float dx = b.x - a.x, dy = b.y - a.y;
  int n = (int)(fmaxf(fabsf(dx), fabsf(dy)) * 1.2f) + 1;
  if (n > 700 || a.z <= 0 || b.z <= 0)
    return;
  for (int i = 0; i < n; i++) {
    float t = float(i) / n;
    dot(a.x + dx * t, a.y + dy * t, c * mix(1, mult, t));
  }
}
// A depth-scattered sky, with the same sun used on the title page.
float dive, emerge, fire, moonX, moonY, moonR;
void sky() {
  float tt = T;
  moonX = .5f + .11f * step(1, 7, tt) - .18f * step(8, 17, tt) +
          .07f * step(20, 28, tt);
  moonY = .414f - .17f * step(0, 7, tt) - .65f * dive + .76f * emerge;
  moonR = .078f + .115f * step(0, 8, tt) + .09f * emerge;
  for (int i = 0; i < W; i++) {
    float u = float(i) / W;
    float x = (u - .5f) * 1.778f;
    float shaft[96];
    for (int k = 0; k < 96; k++) {
      float a = (k - 48) * .039f + T * .018f;
      shaft[k] = .62f + .18f * sinf(19 * a) + .1f * sinf(53 * a) +
                 .09f * sinf(109 * a) + .07f * sinf(211 * a);
    }
    for (int j = 0; j < H; j++) {
      float v = float(j) / H, y = v - .5f;
      float r2 = sq((u - moonX) * 1.778f) + sq(v - moonY);
      float r = sqrtf(r2), d = r - moonR;
      float haze = 1 / (1 + sq(x * 1.4f) + sq(1.7f * (v + .25f)));
      float l = (x + .42f) / (v + 1);
      float k = 48 + l / .039f;
      int h = int(k);
      float ray = mix(shaft[h], shaft[h + 1], k - h);
      V sea = V{.001f, .003f, .012f} +
              V{.012f, .165f, .24f} *
                  (haze * ray * sq(1.15f - v) / (1 + sq((x + .27f) * 1.9f)));
      V c = V{.005f, .009f, .028f} + V{.018f, .048f, .075f} * (.5f * haze) +
            honey * (.023f / (.095f + r2 * 7));
      float cover = step(.55f, .42f, v);
      float sun = 1.24f * step(.001f, -.002f, d) * (.7f + .3f * cover) +
                  .20f / (1 + fabsf(d) * 160);
      c += V{1, .33f + .21f * cover, .07f + .135f * cover} *
           (sun * (1 - .55f * emerge));
      c = mix(c, sea, dive * (1 - emerge));
      c += V{.001f, .003f, .008f} * (1 - fire);
      buf[j * W + i] = c * (1 - .44f * (x * x + y * y));
    }
  }
}
void atmosphere() {
  state = 701;
  for (int i = 0; i < 13600; i++) {
    float x = S() * 19, y = S() * 11, z = R() * 27, seed = R(), a = R(),
          b = R();
    float travel = T * 1.38f + step(0, 7, T) * 7 + step(20, 27, T) * 6;
    float depth = 27 - fmodf(z + travel, 27.f);
    V p = {x + .18f * sinf(T * .63f + a * 41),
           y + .32f * cosf(T * .51f + b * 19), cam - depth};
    P s = proj(p);
    if (s.x < -100 || s.x > W + 100 || s.y < -100 || s.y > H + 100)
      continue;
    float br = (.1f + sq(sq(seed)) * 1.9f) *
               sq(.75f + .25f * sinf(T * (1 + b) + a * 62)) *
               step(27, 14, depth) * step(.3f, 2, depth);
    V c = (a > .61f ? gold : ice) * br * (.6f + .54f * dive);
    float radius = (.022f * sq(seed) + .004f) * s.z;
    if (depth < 5)
      radius += U * (5 - depth) * (1 + 3 * b);
    if (radius > 2.0f)
      c = c * (.65f / radius);
    orb(s.x, s.y, radius, c);
    if (seed > .98f && a > .92f && depth > 5) {
      float w = U * 12 * br;
      streak({s.x - w, s.y, 1}, s, c * .1f, 4);
      streak(s, {s.x + w, s.y, 1}, c * .4f, 0);
    }
  }
}
// A rectified lattice at the horizon turns into a rolling, interwoven field.
void waves() {
  if (T > 10 && T < 23)
    return;
  state = 561;
  float amp = step(0, 4, T), rise = step(5.2f, 8, T), out = step(23, 28, T);
  float visible = 1 - step(7.35f, 9.3f, T) + step(23, 27, T);
  float forward = T * 2.45f + rise * 5;
  for (int j = 0; j < 250; j++) {
    float d = .7f + fmodf(.145f * j - forward + 520.f * .145f, .145f * 250);
    float z = d + forward;
    float opacity = step(37, 25, d) * step(.7f, 2, d) * visible;
    float bg = 1 / (1 + .04f * d * d), fade = .17f + .85f * bg;
    float offset =
        -1.65f + .22f * sinf(.85f * z - T) + 4.7f * rise - 4.4f * out;
    float ph = 1.12f * z - T * 1.7f;
    float base = .62f + .44f * amp + .36f * rise - .8f * out;
    int count = 1200;
    P prev = {-20, -20, -1};
    float lum = 0;
    for (int i = 0; i < count; i++) {
      float x = (float(i) / count - .5f) * d * 2.1f;
      float y =
          offset + base * (.52f * sinf(.75f * x + .52f * z - T) +
                           .46f * cosf(x * 1.18f - .63f * z + T * 1.15f) +
                           .13f * sinf(2.3f * x + ph) +
                           .057f * sinf(3.33f * x + 1.65f * z - T * 2.2f));
      float glitter = R(), id = R();
      P s = proj({x, y, cam - d});
      if (s.z <= 0)
        continue;
      float sunX = (moonX - .5f) * 1.778f;
      float refl =
          1 /
          (1 + sq((x / d * zoom / H - sunX + .059f * sinf(ph + 2 * x)) * 7));
      float shine = sq(sq(.5f + .5f * cosf(ph * .76f - .5f * x))) * .9f + .16f;
      float strength =
          .71f * fade * opacity * (.32f + shine) * (.82f + sq(glitter) * .6f);
      V col = mix(V{.1f, .56f, .81f}, V{1, .49f, .16f}, refl) *
              (strength * (1 + 2 * refl));
      streak(prev, s, col * (.92f + .4f * lum));
      prev = s;
      lum = shine;
      if (id > .82f) {
        float q = sq((id - .82f) * 5.55f);
        orb(s.x, s.y - (glitter - .18f) * s.z * .14f * q,
            U * (.74f + 1.85f * bg * q), col * (.6f + q * 5));
      }
    }
  }
}
// An articulated humpback. Each particle has a persistent coordinate on a
// longitudinal rib, fluke or pectoral fin, and a second orbit in the final sun.
float yaw, bank, pitch, drift, lift, beat, approach;
void fleck(V p, float u, V col, float light, float size) {
  float a = R(), b = R(), c = R(), spin = S(), wind = N(), turb = N();
  float tail = step(.29f, 1.06f, u);
  p.y += tail * 1.23f * sinf(beat - 5.3f * u) + .2f * sinf(beat - 4 * u);
  p.z += tail * .54f * cosf(beat * .63f - 4 * u);
  rotate(p.z, p.y, bank);
  rotate(p.x, p.z, yaw);
  rotate(p.x, p.y, pitch);
  p += V{drift, lift, approach};
  float loose = step(19.6f, 24.8f, T + u * 1.94f + .74f * spin);
  float wake = step(.924f, 1, a) * (.82f + .18f * sinf(c * 32 + T * 1.55f));
  p.x -= wake * 3.5f;
  p.y += wake * wind;
  p.z += wake * turb;
  if (loose > 0) {
    float phi = atan2f(p.y, p.x), len = sqrtf(p.x * p.x + p.y * p.y);
    float angle = phi + loose * (2.6f + .73f * sinf(3 * phi) + .64f * c) +
                  .7f * (T - 21) * loose;
    float radius =
        len + loose * (3.6f + wind * 1.14f + 3 * cosf(3 * phi + T * .77f + u));
    float orbit = TAU * b + T * .76f + 4.8f * loose + wind * .04f;
    float r =
        3.24f + wind * .17f + sq(c) * 1.12f + .13f * sinf(6 * orbit + T * 1.4f);
    float collapse = step(23, 27.6f, T + spin * .87f);
    float finish = step(27.2f, 31.9f, T + wind * .31f);
    r *= 1 - .94f * finish;
    float ribbon = .5f + .5f * cosf(a * 33 + u * 4);
    V goal = {cosf(orbit) * r, sinf(orbit) * r + .7f,
              1.04f * turb * (1 - finish)};
    V burst = {cosf(angle) * radius, sinf(angle) * radius * .74f,
               p.z + loose * (wind * 1.7f + 3.3f)};
    p = mix(burst, goal, collapse);
    col = mix(col, mix(honey, white, ribbon * .42f), loose);
    light = mix(light, .022f + .019f * ribbon, collapse) * (1 - .97f * finish);
  }
  P s = proj(p);
  if (s.z < 0 || s.x < 0 || s.y < 0 || s.x > W || s.y > H)
    return;
  float dim = sat(sq(U * 130 / s.z) * .75f + .21f);
  float twinkle = .38f + sq(.5f + .5f * cosf(c * 63 + T * (1 + b * 4)));
  float power = .53f * dim * light * twinkle * (.6f + sq(sq(a)) * 2);
  V color = col * (power * (1 - wake * .85f));
  if (size > 1.1f || a > .989f)
    orb(s.x, s.y, (size + .67f) * U, color * 1.2f);
  else
    dot(s.x, s.y, color);
}
void whale() {
  if (T < 6.8f)
    return;
  state = 9821;
  float pan = step(7, 13, T), wide = step(11, 16.9f, T),
        turn = step(15.5f, 22, T);
  beat = 1.43f * T;
  yaw = .87f - .98f * pan + .44f * wide - .98f * turn;
  bank = -.29f + .19f * sinf(.72f * T) - .19f * wide - .24f * turn;
  pitch = .14f + .10f * sinf(.8f * T) + .15f * wide + .29f * turn;
  drift = -14.6f + 11.8f * pan + 2.95f * wide + .56f * turn;
  lift = .24f + .44f * cosf(T * .56f) + .21f * wide + .32f * turn;
  approach = 5.45f - 9.15f * wide + 2.1f * turn;
  // The taper of the back and jaw follows an asymmetric body of revolution.
  for (int i = 0; i < 227000; i++) {
    float u = R(), v = R(), key = R(), q = R();
    bool line = i % 5 < 2;
    if (line)
      v = floorf(v * 83) / 83 + .00044f * S();
    float theta = v * TAU, ny = sinf(theta), nz = cosf(theta);
    float radius =
        1.44f * powf(sat(1 - sq((u - .299f) / (u < .299f ? .299f : .78f))),
                     u < .299f ? .44f : 2.27f);
    radius += .079f * step(.7f, .9f, u);
    float jaw = step(.42f, .1f, u) * step(.1f, -.3f, ny);
    float lip = .21f - 1.93f * u + .05f * sinf(10 * u);
    float mouth = step(.025f, .008f, fabsf(ny - lip)) * step(.27f, .205f, u);
    float edge = .42f + .58f * sq(ny);
    float pleats = jaw * (line ? 2.8f : .14f);
    float x = 6.24f - u * 11.93f;
    float y =
        ny * radius * (1 + .08f * jaw) + .12f - .29f * step(.55f, .98f, u);
    float z = nz * radius * (.84f + .16f * step(.35f, .03f, u));
    float pattern =
        sinf(29 * u + 5 * theta + 2 * sinf(u * 17 + theta * 3) + .47f * T);
    float belt = step(.83f, .995f, pattern);
    float luminance = .044f + edge * .34f + pleats + .21f * belt + 4.9f * mouth;
    if (!line)
      luminance *= .36f;
    luminance *= .51f + .49f * step(.95f, .49f, u);
    V color = mix(V{.016f, .15f, .43f}, ice, edge);
    color = mix(color, gold,
                sat(.22f * pleats + .7f * mouth + .48f * belt +
                    step(.68f, 1, ny) * .96f + step(.91f, .98f, q)));
    if (key > .947f) {
      luminance *= 3.2f;
      color = mix(gold, white, q);
    }
    float eye = sq((x - 3.58f) * .9f) + sq(y + .23f);
    if (eye < .050f)
      luminance = eye < .004f ? 9 : 0;
    fleck({x, y, z}, u, color, luminance, key > .994f ? 1.65f : .64f);
  }
  for (int side = -1; side <= 1; side += 2) {
    for (int i = 0; i < 33500; i++) {
      float u = R(), v = R(), a = R();
      float t = side * u;
      float span = sqrtf(u * (1 - u));
      float length = .19f * (1 - u) + 3.38f * span * (1 - .39f * u);
      float x = -5.36f - u * (.19f + 1.94f * u) - v * length;
      float y = .32f * u + .34f * sinf(PI * u) - .17f * v +
                .19f * cosf(beat - 5.3f) * (x + 5.72f) - .17f;
      fleck({x, y, 3.08f * t}, 1, mix(ice, gold, step(.65f, 1, v)),
            (.22f + step(.91f, 1, v) * .64f) * (.33f + a * a), .73f);
      // Long scalloped flippers pivot at the shoulder.
      float w = R(), h = R(), r = R();
      float scallop = .053f * sinf(39 * w) * step(.1f, .45f, w);
      float xx = 2.73f - w * 2.6f -
                 h * (.47f * (1 - w) + 1.34f * sqrtf(w * (1 - w))) + scallop;
      float yy = -.37f - w * (1.56f + .47f * cosf(.81f * T)) -
                 .47f * sinf(PI * w) + .17f * h;
      float zz = side * (1.02f + 2.07f * w - .51f * sq(w));
      fleck({xx, yy, zz}, .32f + .24f * w, mix(mint, gold, r),
            (.19f + step(.65f, 1, h) * .85f + step(.07f, 0, h)) *
                (.13f + r * r),
            .68f);
    }
  }
  for (int i = 0; i < 4100; i++) {
    float u = R(), v = R();
    fleck({-.62f - u * 1.24f - .77f * v, 1.21f - .32f * u + .53f * v * (1 - u),
           S() * .083f},
          .62f, ice, .21f, .64f);
  }
}
void shoal() {
  if (T < 6 || T > 24)
    return;
  state = 6591;
  for (int group = 0; group < 3; group++)
    for (int i = 0; i < 570; i++) {
      float u = R(), n = N(), m = N(), k = R(), t = R();
      float angle = u * 3.7f + T * .53f + group * 2.1f;
      float x = cosf(angle) * (10 + 1.3f * n);
      float y = sinf(angle * 2 + group * .71f) * (1.6f + u) + m * .55f +
                group * 2.1f - 2;
      float z = 6 * sinf(angle) + n - .32f;
      V p{x, y, z}, dir{-sinf(angle), .48f * cosf(angle * 2 + group * .71f),
                        .6f * cosf(angle)};
      float size = .034f + .066f * k;
      P center = proj(p), tail = proj(p - dir * size),
        head = proj(p + dir * size);
      float flash = sq(.5f + .5f * sinf(12 * u + T * 1.9f + t * 35));
      V c = mix(mint, gold, t) *
            ((.057f + .53f * flash) * step(6.5f, 9, T) * step(24, 20, T) *
             step(.95f, .6f, u) * step(.0f, .17f, u));
      streak(head, center, c * .6f, 1);
      streak(center, tail, c, .04f);
      orb(center.x, center.y, size * center.z * .26f, c * .75f);
      float fin = size * tail.z * .18f * (head.x > tail.x ? 1 : -1);
      streak(tail, {tail.x - fin, tail.y + fin, 1}, c * .5f, .09f);
      streak(tail, {tail.x - fin, tail.y - fin, 1}, c * .5f, .09f);
    }
}
// Two separable low-pass scales give the filaments a halo without losing the
// core.
void glow(int scale, int radius, float weight) {
  int a = W / scale + 2, b = H / scale + 2;
  V *down = ((V *)calloc(a * b, sizeof(V))),
    *tmp = ((V *)calloc(a * b, sizeof(V)));
  for (int j = 0; j < H; j++) {
    V *dst = down + j / scale * a;
    for (int i = 0; i < W; i++)
      dst[i / scale] += buf[j * W + i] * (1.f / (scale * scale));
  }
  for (int pass = 0; pass < 3; pass++) {
    for (int j = 0; j < b; j++)
      for (int i = 0; i < a; i++) {
        V v = {};
        for (int k = -radius; k <= radius; k++)
          if (i + k >= 0 && i + k < a)
            v += down[j * a + i + k];
        tmp[j * a + i] = v * (1.f / (2 * radius + 1));
      }
    for (int j = 0; j < b; j++)
      for (int i = 0; i < a; i++) {
        V v = {};
        for (int k = -radius; k <= radius; k++)
          if (j + k >= 0 && j + k < b)
            v += tmp[(j + k) * a + i];
        down[j * a + i] = v * (1.f / (2 * radius + 1));
      }
  }
  for (int j = 0; j < H; j++) {
    int row = j / scale;
    float v = float(j % scale) / scale;
    for (int i = 0; i < W; i++) {
      int col = i / scale;
      float u = float(i % scale) / scale;
      V *p = down + row * a + col;
      buf[j * W + i] +=
          mix(mix(p[0], p[1], u), mix(p[a], p[a + 1], u), v) * weight;
    }
  }
  free(down);
  free(tmp);
}
float lut[65536];
unsigned char grade(float c, float noise) {
  int k = (int)(c * 5800);
  return sat((lut[k < 65536 ? k : 65535] + noise) / 255) * 255;
}
void frame(float time) {
  T = time;
  fire = step(21, 27, T);
  dive = step(6.55f, 8.05f, T);
  emerge = step(24, 28, T);
  cam = 11.1f;
  zoom = H * (1.02f + .17f * sinf(.33f * T) + .18f * step(13, 18, T));
  roll = .10f * sinf(.92f * T) + .52f * step(5, 8, T) - .65f * step(8, 12, T) +
         .12f * step(14, 17, T) + TAU * step(19, 26, T);
  cr = cosf(roll);
  sr = sinf(roll);
  sky();
  waves();
  atmosphere();
  shoal();
  whale();
  glow(W >= 1440 ? 4 : 2, 2, .39f);
  glow(W >= 1440 ? 16 : 8, 3, .34f);
  state = 2471;
  float flash = step(30.3f, 31.9f, T);
  for (int i = 0; i < W * H; i++) {
    V c = buf[i];
    float grain = 1.65f * S() + .5f;
    rgb[i * 3] = mix(grade(c.x, grain), 249, flash);
    rgb[i * 3 + 1] = mix(grade(c.y, grain), 248, flash);
    rgb[i * 3 + 2] = mix(grade(c.z, grain), 244, flash);
  }
}
int main(int argc, char **argv) {
  if (argc < 4)
    return 1;
  W = atoi(argv[1]);
  H = W * 9 / 16;
  U = H / 900.f;
  buf = (V *)malloc(W * H * sizeof(V));
  rgb = (unsigned char *)malloc(W * H * 3);
  for (int i = 0; i < 65536; i++) {
    float x = .83f * i / 5800.f;
    lut[i] =
        254 *
        powf((x * (2.51f * x + .03f)) / (x * (2.43f * x + .59f) + .14f), .54f);
  }
  if (argc == 4) {
    frame(atof(argv[2]));
    FILE *f = fopen(argv[3], "wb");
    fprintf(f, "P6\n%d %d\n255\n", W, H);
    fwrite(rgb, 1, W * H * 3, f);
    fclose(f);
  } else
    for (int tick = atoi(argv[2]); tick < atoi(argv[3]); tick++) {
      frame(float(tick) / atof(argv[4]));
      fwrite(rgb, 1, W * H * 3, stdout);
      if (tick % 24 == 0)
        fprintf(stderr, "%d  %.3f\n", tick, clock() / float(CLOCKS_PER_SEC));
    }
}
