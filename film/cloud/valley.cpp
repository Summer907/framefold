// Coordinates are in units of frame height, with the camera looking down -Z.
// Reuse the triangle rasterizer and frame rotations from the kinetic sculpture.
#include "../form/studio.hpp"

constexpr int N = 1024;
float turbulence[N * N];
struct Color {
  unsigned char r, g, b, a;
};
struct Texture {
  int w, h;
  Color *data;
  void load(const char *root, const char *name, int width, int height) {
    char path[1024];
    snprintf(path, sizeof path, "%s/%s.rgba", root, name);
    FILE *input = fopen(path, "rb");
    w = width;
    h = height;
    data = (Color *)malloc(w * h * sizeof(Color));
    if (!input || fread(data, sizeof(Color), w * h, input) != size_t(w * h)) {
      fprintf(stderr, "Missing texture %s\n", path);
      exit(1);
    }
    fclose(input);
  }
};
Texture peaks, water;
V *screen;
constexpr V ivory = {.986f, .968f, .917f}, mist = {1, .978f, .924f},
            teal = {.032f, .216f, .249f}, gold = {1, .684f, .224f},
            amber = {1, .895f, .613f};

float fraction(float x) { return x - floorf(x); }
float wave(float x) { return sinf(x * tau); }
void makeClouds() {
  for (int y = 0; y < N; ++y)
    for (int x = 0; x < N; ++x) {
      float n = 0, weight = .5f;
      for (int f = 4; f <= 512; f *= 2) {
        float px = (float)x * f / N, py = (float)y * f / N;
        // Wrap the noise lattice, so a slow pan never exposes an edge.
        int i = int(px), j = int(py);
        float u = ease(px - i), v = ease(py - j);
        auto a = [&](int r, int s) {
          return hash(450 + (r % f) * 97 + (s % f) * 1537 + f);
        };
        n += weight * mix(mix(a(i, j), a(i + 1, j), u),
                          mix(a(i, j + 1), a(i + 1, j + 1), u), v);
        weight *= .56f;
      }
      turbulence[y * N + x] = n;
    }
}
inline float cloud(float x, float y) {
  return turbulence[((int(y) & 1023) << 10) + (int(x) & 1023)];
}
inline V color(Color c) {
  return V{float(c.r), float(c.g), float(c.b)} * (1.f / 255);
}
inline V sample(Texture tex, float x, float y, float &alpha) {
  x = clamp(x, 0, tex.w - 1.001f);
  y = clamp(y, 0, tex.h - 1.001f);
  auto p = tex.data + int(y) * tex.w + int(x);
  float u = x - int(x), v = y - int(y);
  alpha = mix(mix(float(p[0].a), float(p[1].a), u),
              mix(float(p[tex.w].a), float(p[tex.w + 1].a), u), v) /
          255.f;
  return mix(mix(color(p[0]), color(p[1]), u),
             mix(color(p[tex.w]), color(p[tex.w + 1]), u), v);
}
inline int clip(int v, int hi) { return v < 0 ? 0 : v > hi ? hi : v; }
inline float sx(float u) { return W * .5f + u * H; }
inline float sy(float v) { return H * (.5f - v); }
struct Camera {
  float x, y, z, roll, heading, pitch;
  V project(float px, float py, float pz) const {
    float d = pz - z, c = cosf(heading), s = sinf(heading);
    float dz = d * c + (px - x) * s, dx = (px - x) * c - d * s;
    float dy = (py - y) * cosf(pitch) - dz * sinf(pitch);
    dz = dz * cosf(pitch) + (py - y) * sinf(pitch);
    return {(dx * cosf(roll) - dy * sinf(roll)) / dz,
            (dx * sinf(roll) + dy * cosf(roll)) / dz, dz};
  }
};
float river(float z) { return 7.7f * sinf(z * .068f) + 4.3f * sinf(z * .115f); }
Camera flight(float t) {
  float travel = 11 * t * ramp(t, 0, 3) + .75f * t;
  float up = ramp(t, 7, 15), rise = ramp(t, 10, 14);
  float x = river(travel),
        y = .94f + 1.52f * sinf(t * .95f) + up * 4.3f + rise * 8;
  float heading = atanf((river(travel + 14) - x) / 14) * .66f;
  return {x,       y,
          travel,  (.185f * sinf(t * 1.26f - .86f) - .028f) * ramp(t, 0, 2.4f),
          heading, -.04f + .064f * sinf(t * .75f) + rise * .31f};
}
// A layer of mineral pigment is mounted in space. Its lower edge dissolves
// into the cloud deck, and its distance determines the strength of the wash.
void mountain(Camera cam, float mx, float my, float mz, float w, float h,
              int kind, int seed, float t) {
  V p = cam.project(mx, my, mz);
  if (p.z < 1.2f || p.z > 147)
    return;
  float width = w / p.z, height = h / p.z, ca = cosf(cam.roll),
        sa = sinf(cam.roll);
  float dx = (width * ca + height * fabsf(sa)) * .5f,
        dy = (height * ca + width * fabsf(sa)) * .5f;
  int x0 = clip(sx(p.x - dx), W), x1 = clip(sx(p.x + dx) + 1, W);
  int y0 = clip(sy(p.y + dy), H), y1 = clip(sy(p.y - dy) + 1, H);
  if (x0 >= x1 || y0 >= y1)
    return;
  float fade = (.98f - .91f * ramp(p.z, 6, 100)) * (1 - ramp(p.z, 111, 147)) *
               ramp(p.z, 1.2f, 4.8f);
  float flip = hash(seed + 216) > .5f ? 1 : -1;
  float atmosphere = ramp(p.z, 5, 77);
  V fog = mix(mist, V{.78f, .855f, .803f}, atmosphere * .77f);
  float k = hash(seed + 244) * 924;
  V tint = mix(V{.66f, .92f, .94f}, V{1, .96f, .85f}, hash(seed + 26));
  float baseTint = hash(seed + 36) * .13f;
  for (int j = y0; j < y1; j++) {
    float uy = .5f - j / float(H) - p.y;
    float q = (x0 - W * .5f) / H - p.x;
    float u = .5f + (q * ca + uy * sa) * flip / width,
          v = .5f + (q * sa - uy * ca) / height;
    for (int i = x0; i < x1;
         i++, u += ca * flip / (H * width), v += sa / (H * height)) {
      if (u < .003f || u > .997f || v < .001f || v > .994f)
        continue;
      float a;
      V pigment = sample(peaks, (kind + u) * 724, v * 723, a);
      if (a < .025f)
        continue;
      float vapour = cloud(u * 403 + k + 6 * t, v * 919 + 158 + seed);
      float cut = ramp(v + vapour * .33f, .68f, 1.06f);
      float edge = ramp(fminf(u, 1 - u), 0, .092f) * ramp(v, 0, .022f) *
                   (1 - ramp(v, .83f, .98f));
      float cloudBelt =
          ramp(v + .25f * vapour, .43f, .72f) * ramp(vapour, .43f, .89f);
      float light = clamp(1.12f - .5f * v + .33f * (u - .5f));
      V ink = pigment * tint * light + teal * baseTint;
      ink = mix(ink, fog, clamp(atmosphere * .28f + .32f * cloudBelt));
      V &dst = screen[j * W + i];
      dst = mix(dst, ink, edge * a * fade * (1 - cut));
    }
  }
}
void valley(float t) {
  Camera cam = flight(t);
  // Sky, layers of receding mist and soft fibres of silk.
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      float u = x / float(W), v = y / float(H);
      float n = cloud(x * 499.f / H + t * 5 + cam.x * 8, y * 953.f / H - t * 9);
      screen[y * W + x] = mix(V{.55f, .75f, .735f}, mist,
                              clamp(.62f + .47f * v + .25f * (n - .54f))) +
                          V{.061f, .04f, .02f} * u;
    }
  for (int i = 52; i >= 0; i--) {
    float z = 7.f * i;
    if (z < cam.z - 13 || z > cam.z + 161)
      continue;
    int seed = 47 * i;
    for (int side = -1; side <= 1; side += 2) {
      seed += 122;
      float offset = side * (11 + 12 * hash(seed + 19));
      float m = river(z) + offset;
      float w = 14 + hash(seed + 3) * 21;
      float h = w * (.65f + .51f * hash(seed + 2));
      float y = -h * .36f + 2.3f + 5.2f * hash(seed + 5);
      mountain(cam, m + side * (15 + hash(seed + 23) * 24), y + 7, z + 2,
               w * 1.45f, h * 1.3f, (i + 2) % 3, seed + 22, t);
      mountain(cam, m, y, z + 3 * hash(seed + 6), w, h,
               int(hash(seed + 9) * 2.999f), seed, t);
    }
  }
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      float u = (i - W * .5f) / H, v = j / float(H);
      float level = v + u * sinf(cam.roll);
      float haze =
          cloud(236 + u * 351 + cam.x * 17 + t * 8, level * 1530 - t * 65);
      float swirls = cloud(u * 762 + t * 23, level * 2236 - t * 94);
      float alpha =
          ramp(haze * .69f + swirls * .31f + .35f * level, .66f, .99f) *
          (.23f + .77f * ramp(level, .25f, .71f));
      V &dst = screen[j * W + i];
      dst = mix(dst, ivory,
                clamp(alpha * .81f + .48f * ramp(level, .73f, 1.14f)));
    }
}
void sparkle(float u, float v, float r, V shade) {
  float x = sx(u), y = sy(v), s = fmaxf(.77f, r * H);
  int x0 = clip(int(x - 2 * s), W), x1 = clip(int(x + 2 * s + 1), W);
  int y0 = clip(int(y - 2 * s), H), y1 = clip(int(y + 2 * s + 1), H);
  for (int j = y0; j < y1; j++)
    for (int i = x0; i < x1; i++) {
      float d = (square(i - x) + square(j - y)) / (s * s);
      float k = 1 - clamp(d * .25f);
      V &dst = screen[j * W + i];
      dst = dst + shade * (k * k / (1 + d * 6));
    }
}
// Turquoise and gilded dust seen from inside the current of migrating cranes.
void galaxy(float t, float intensity) {
  float turn = t * .235f + tau * ramp(t, 3, 12);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      float u = (x - W * .5f) / H, v = .5f - y / float(H);
      float x1 = u * cosf(turn) + v * sinf(turn),
            y1 = v * cosf(turn) - u * sinf(turn);
      float n = cloud(x1 * 317 + t * 8, y1 * 503 + 201);
      float a = cloud(x1 * 508 + n * 126, y1 * 741 + t * 14 + 81);
      float lum = ramp(.9f * n + .62f * a - .22f * (u * u + v * v), .5f, 1.45f);
      V hue = mix(V{.006f, .037f, .119f}, V{.058f, .56f, .56f}, lum * lum);
      hue = hue + V{.05f, .14f, .124f} * clamp(1 - 1.45f * (u * u + v * v));
      screen[y * W + x] = hue;
    }
  for (int i = 0; i < 6100; i++) {
    float x = hash(i * 17) * 2.9f - 1.45f, y = hash(i * 17 + 2) * 2.9f - 1.45f;
    float spin = turn * .19f;
    float mag = hash(i * 17 + 3);
    float r = .0003f + .0013f * square(mag);
    sparkle(x * cosf(spin) - y * sinf(spin), x * sinf(spin) + y * cosf(spin), r,
            amber * (.84f * mag * (.6f + .4f * wave(.21f * t + 13 * mag))));
  }
  // Fine, unbroken lines of light inside the larger star current.
  for (int family = 0; family < 3; family++) {
    for (int strand = 0; strand < 11; strand++) {
      float knot = hash(family * 100 + strand);
      float angle = turn * .84f + family * tau / 3 + knot * .24f;
      float offset = 1.12f * wave(t * .076f + family * .35f);
      for (int j = 0; j < 3000; j++) {
        float z = 2.5f + j * .009f;
        float r =
            2.42f + .85f * sinf(.59f * z + t * .62f) + .26f * knot + offset;
        float a =
            angle + .353f * z + .47f * sinf(t * .74f + z * .42f + knot * .34f);
        float x = (r * cosf(a) + 1.28f * sinf(.75f * t + .29f * z)) / z;
        float y = (r * sinf(a) + .74f * cosf(.43f * t + .17f * z)) / z;
        if (fabsf(x) > .9f || fabsf(y) > .52f)
          continue;
        float bright =
            (.2f +
             .8f * square(.5f + .5f * sinf(1.5f * z + 3 * t + strand * .41f))) *
            intensity;
        V hue = family == 2 ? V{.18f, .86f, .91f} : amber;
        float fade = ramp(z, 2.5f, 4) * (1 - ramp(z, 17, 29));
        sparkle(x, y, .009f / z, hue * (.33f * bright * fade));
        if (j % 18 == 0)
          sparkle(x, y, .041f / z, hue * (.065f * bright * fade));
      }
    }
  }
  // Four ribbons of stars passing through the depth of the camera frustum.
  float speed = 2.15f * t + 6 * ramp(t, 6, 10);
  for (int i = 0; i < 38500; i++) {
    int j = i * 11;
    float z = fraction(hash(j) - speed / 42) * 42 + .62f;
    float a = (z * .35f + 1.4f * sinf(z * .12f + t * .27f)) + turn * .86f +
              pi * .5f * (i % 4);
    float scatter = hash(j + 2) + hash(j + 3) + hash(j + 4) - 1.5f;
    float radius = 3.1f + 1.38f * wave(z * .048f + t * .055f) +
                   scatter * (1.5f + 1.24f * wave(t * .09f));
    a += .32f * (hash(j + 5) - .5f) + .16f * scatter;
    float x = radius * cosf(a) + 1.45f * sinf(t * .53f + z * .27f);
    float y = radius * sinf(a) + .8f * cosf(z * .21f + t * .73f);
    float k = clamp((30 - z) * .062f, .12f, 1) * (.2f + .8f * hash(j + 6)) *
              intensity;
    if (fabsf(x / z) > .91f || fabsf(y / z) > .54f)
      continue;
    V hue = i % 4 == 1 ? V{.29f, .83f, .81f} : mix(gold, amber, hash(j + 7));
    sparkle(x / z, y / z, (.004f + .014f * hash(j + 9)) / z, hue * k);
    if (i % 41 == 0)
      sparkle(x / z, y / z, .108f / z, hue * (.32f * k));
  }
}
void lake(float t) {
  float q = ramp(t, 0, 10), zoom = 1 + 1.95f * square(1 - q);
  float focusX = .5f + .23f * square(1 - q),
        focusY = .5f - .163f * square(1 - q);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      float u = focusX + (i / float(W) - .5f) / zoom,
            v = focusY + (j / float(H) - .5f) / zoom;
      float strength = ramp(v, .69f, .88f) * (1 - ramp(t, 9, 11));
      float ripples = cloud(353 * u + 9 * t, 4923 * v - 38 * t) - .53f;
      float alpha;
      screen[j * W + i] = sample(water, (u + strength * ripples * .011f) * 1671,
                                 (v + strength * ripples * .005f) * 940, alpha);
    }
  for (int i = 0; i < 2450; i++) {
    float phase = hash(12 * i);
    float x = (hash(12 * i + 2) + .021f * wave(t * .072f + phase) - focusX) *
              zoom * W / H;
    float y = (focusY - fraction(hash(12 * i + 4) - t * phase * .027f)) * zoom;
    float size = .0006f + square(hash(i + 2960)) * .0021f;
    float a = (.4f + .4f * wave(t * (.07f + phase * .25f) + phase)) *
              (1 - ramp(t, 7, 10.7f));
    sparkle(x, y, size, gold * a);
    if (i % 9 == 0)
      sparkle(x, y, size * 8, gold * (a * .15f));
  }
}
// Folded paper in three dimensions. The two halves flex at the wing root
// and the trailing tips follow a fraction of a beat later.
void crane(Frame f, float size, float phase, float nightness, float alpha,
           int seed) {
  if (-f.origin.z < .38f || fabsf(f.origin.x) > -f.origin.z + size * 2 ||
      fabsf(f.origin.y) > -f.origin.z * .6f + size * 2)
    return;
  V base = mix(V{1, .977f, .898f}, V{1, .752f, .273f}, nightness);
  auto pt = [&](V p) { return f.at(p * size); };
  auto fold = [&](V a, V b, V c, float value) {
    V A = pt(a), B = pt(b), C = pt(c);
    V u = B - A, v = C - A;
    V n = unit(
        {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x});
    float glint = fabsf(dot(n, {-.45f, .783f, -.431f}));
    V shade = base * value + V{.115f, .104f, .093f} * (glint - .43f);
    shade = mix(shade, V{.223f, .416f, .421f},
                .57f * clamp(1 - value) * (1 - nightness));
    shade = shade + amber * (nightness * (.12f + .65f * shine(glint)));
    if (value < 0)
      shade = mix(V{.71f, .174f, .057f}, gold, nightness);
    // The original rasterizer stores a perspective-correct normal. A constant
    // here carries the opacity through depth testing to the composite step.
    Point p = {A, {alpha, 0, 0}}, q = {B, {alpha, 0, 0}},
          r = {C, {alpha, 0, 0}};
    face(p, q, r, r, shade);
  };
  float bend = .74f * sinf(phase) + .18f, tip = bend - .25f * cosf(phase);
  for (int s = -1; s <= 1; s += 2) {
    V nose = {0, .035f, -.42f}, tail = {0, 0, .56f}, crest = {0, .32f, .09f},
      root = {s * .196f, .035f, .06f};
    V belly = {0, -.182f, .035f};
    V shoulder = {s * (.19f + .53f * cosf(bend)), .53f * sinf(bend), -.12f};
    V wing = {s * (.19f + .53f * cosf(bend) + .88f * cosf(tip)),
              .53f * sinf(bend) + .88f * sinf(tip), .42f};
    V mid = {s * (.19f + .42f * cosf(bend)), .42f * sinf(bend) - .037f, .41f};
    V elbow = {s * (.19f + .55f * cosf(bend)), .55f * sinf(bend) + .049f,
               .156f};
    fold(nose, root, crest, .84f);
    fold(root, tail, crest, 1);
    fold(nose, belly, root, .58f);
    fold(root, belly, tail, .72f);
    fold(shoulder, root, nose, .82f);
    fold(shoulder, root, elbow, 1.03f);
    fold(elbow, root, mid, .8f);
    fold(root, tail, mid, .66f);
    fold(shoulder, elbow, wing, 1.03f);
    fold(elbow, mid, wing, .84f);
    fold(mid, tail, wing, .95f);
    V neck = {0, .62f, -1.03f}, jaw = {s * .037f, .51f, -1.02f},
      beak = {0, .43f, -1.32f};
    fold(root, nose, neck, .69f);
    fold(crest, root, neck, .94f);
    fold(neck, nose, jaw, .91f);
    fold(neck, beak, jaw, -1);
    V spine = {0, .41f, 1.24f};
    fold(tail, crest, spine, .84f);
    fold(tail, root, spine, .98f);
  }
  if (nightness > .1f && alpha > .2f) {
    float z = -f.origin.z;
    sparkle(f.origin.x / z, f.origin.y / z, fminf(.18f, size * .98f / z),
            gold * (.27f * nightness * alpha * (.55f + hash(seed))));
  }
}
void birds(float t) {
  memset(pixels, 0, sizeof(Sample) * W * H);
  const float dark = ramp(t, 12, 15);
  if (t < 17) {
    for (int i = 0; i < 29; i++) {
      float prog = t * 1.7f;
      float z = 4 + hash(i + 5) * 12;
      float off = hash(i + 64);
      float x = .8f - .074f * t + .3f * sinf(.74f * t + i * .35f) +
                .54f * (off - .5f);
      float y = .23f * wave(.074f * t + .035f * i) - .16f + .49f * (off - .5f) +
                .18f * ramp(t, 7, 11);
      float a = .88f * ramp(t, .6f, 2.2f) * (1 - ramp(t, 11.5f, 16.3f));
      crane(Frame()
                .move(x * z, y * z, -z)
                .rz(.53f * wave(.17f * t + .46f * off))
                .ry(.51f + .55f * sinf(i + t * .63f))
                .rx(.19f),
            .14f + hash(i * 87) * .23f, prog * 2 + off * 6, dark, a, i);
    }
  }
  if (t > 12 && t < 29) {
    float time = t - 12;
    float wind = 3.83f * time;
    for (int i = 0; i < 460; i++) {
      float z = 1.05f + fraction(hash(i * 17) - wind * .013f) * 50;
      float angle =
          z * .238f + .47f * time + tau * ramp(time, 2, 10) + pi * (i % 2);
      float r = 1.32f + hash(i * 9 + 123) * 3.41f;
      angle += .94f * (hash(i * 2 + 41) - .5f);
      float x = cosf(angle) * r + .88f * wave(.058f * z + .1f * time);
      float y = sinf(angle) * r + .67f * sinf(.5f * z + .5f * time);
      float a = ramp(t, 13, 15) * (1 - ramp(t, 24, 28)) *
                (1 - ramp(z, 36, 51)) * ramp(z, 1.05f, 2.85f);
      float s = .064f + .156f * hash(i * 121 + 4);
      crane(Frame()
                .move(x, y, -z)
                .rz(angle + 1.14f)
                .ry(-.65f - .29f * sinf(time + i))
                .rx(.12f),
            s, 3.9f * time + i * 2.35f, 1, a, i);
    }
  }
  if (t < 27) {
    float phase = t * 3.2f + 1.5f * sinf(t * .8f);
    float ascent = ramp(t, 9, 13);
    float x = mix(1.34f, .12f, ramp(t, 0, 1.82f)) -
              (.31f * sinf((t - 1.1f) * .84f) + .084f * sinf(t * 1.82f)) +
              .19f * ramp(t, 20, 25);
    float y = -.47f + .445f * ramp(t, .15f, 1.65f) +
              .114f * sinf((t - 1.65f) * 1.46f) + .085f * sinf(t * 1.07f);
    float z = 2.77f + 5.8f * ramp(t, 1.86f, 4.98f) - 3.94f * ramp(t, 6, 9) +
              3.42f * ascent - 5.2f * ramp(t, 14.4f, 17.4f) +
              8.3f * ramp(t, 17.4f, 21.2f) + 35 * ramp(t, 22, 26);
    float yaw = .96f * (1 - ramp(t, 1.25f, 3.8f)) +
                .88f * cosf((t - 1.4f) * .88f) + .39f * sinf(.46f * t);
    float bank = .43f * sinf(t * 1.41f) + tau * ramp(t, 13.7f, 20.2f);
    Frame root = Frame()
                     .move(x * z, y * z, -z)
                     .rz(bank)
                     .ry(yaw)
                     .rx(.25f * sinf(t * .8f) + .088f);
    crane(root, 1, phase, dark, ramp(t, .1f, .45f) * (1 - ramp(t, 24, 26)), 22);
  }
  if (t > 26) {
    for (int i = 0; i < 18; i++) {
      float u = hash(i + 124), v = hash(i * 93 + 527);
      float x = .97f - (t - 26) * .167f + .35f * wave(u) - .26f * i / 17;
      float y = .36f - (t - 26) * .021f + .25f * (v - .5f) +
                .05f * wave(.16f * t + u);
      float z = 6 + u * 15;
      float a = .82f * ramp(t, 26, 27.8f) * (1 - ramp(t, 31, 34.8f));
      crane(Frame()
                .move(x * z, y * z, -z)
                .rz(.05f + .13f * wave(t * .21f + v))
                .ry(1.35f),
            .122f + .13f * (1 - u), 2.62f * t + i * 1.4f, 1, a, i);
    }
  }
  for (int i = 0; i < W * H; i++) {
    if (pixels[i].depth > 0) {
      auto p = pixels[i];
      float alpha = p.n.x / p.depth;
      V out = p.color;
      if (t > 25)
        out = mix(out, V{.034f, .139f, .131f}, ramp(t, 25, 27.5f));
      screen[i] = mix(screen[i], out, alpha);
    }
  }
}
// An iris of hand-laid gold expands beyond the edges of the screen.
void opening(float t) {
  float q = ramp(t, .04f, 2.24f);
  float x = .388f * (1 - q), r = .359f + .99f * q;
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      float u = (i - W * .5f) / H, v = .5f - j / float(H);
      float d = sqrtf(square(u - x) + square(v - .011f)) - r;
      V &pixel = screen[j * W + i];
      float grain = hash(i + j * W);
      V paper = V{.983f, .967f, .923f} +
                V{1, .89f, .58f} * ((grain - .5f) * .03f +
                                    (cloud(i * 1.7f, j * 1.7f) - .56f) * .036f);
      pixel = mix(pixel, paper, ramp(d, -.002f, .0007f));
      float stroke = ramp(d, .006f, .007f) * (1 - ramp(d, .0084f, .0096f)) +
                     ramp(d, .012f, .013f) * (1 - ramp(d, .0133f, .0143f));
      pixel =
          mix(pixel, mix(V{.63f, .412f, .164f}, amber, grain * .83f), stroke);
    }
}
void draw(float t) {
  if (t < 13)
    valley(t);
  else if (t < 25)
    galaxy(t - 13, ramp(t, 13, 15));
  else
    lake(t - 25);
  if (t < 2.3f)
    opening(t);
  if (t > 10.8f && t < 15.3f) {
    float amount = t < 13 ? ramp(t, 10.8f, 13) : 1 - ramp(t, 13, 15.3f);
    for (int j = 0; j < H; j++)
      for (int i = 0; i < W; i++) {
        float n = cloud(i * 615.f / H + 27 * t, j * 813.f / H + 134 * t);
        float a = ramp(amount + n * .43f, .22f, .965f);
        V &p = screen[j * W + i];
        p = mix(p, mix(ivory, V{.83f, .932f, .955f}, n), a);
      }
  }
  if (t > 22 && t < 26.5f) {
    float q = t < 25 ? ramp(t, 22, 25) : 1 - ramp(t, 25, 26.5f);
    for (int j = 0; j < H; j++)
      for (int i = 0; i < W; i++) {
        float d = sqrtf(square((i - W * .5f) / H) + square(j / float(H) - .5f));
        float a = clamp((1.56f * q - d) * 1.8f);
        V &p = screen[j * W + i];
        p = mix(p, mix(amber, V{1, 1, .956f}, a), a);
      }
  }
  birds(t);
  // Airborne fragments of gold leaf give the moving eye a near field.
  if (t > 0 && t < 25)
    for (int j = 0; j < 1850; j++) {
      float z = .37f + 12 * fraction(hash(j * 37) - t * .159f -
                                     ramp(t, 20, 25) * 1.36f);
      float x = (hash(j * 71 + 7) - .5f) * 12 + 1.14f * sinf(t + j);
      float y = (hash(j * 5 + 19) - .5f) * 7.1f + .47f * cosf(j - t * .5f);
      if (fabsf(x / z) > .93f || fabsf(y / z) > .54f)
        continue;
      float fade =
          ramp(t, .05f, 1.2f) * (1 - ramp(t, 22, 25)) * ramp(z, .37f, 1);
      float b = (.26f + .85f * hash(j * 5 + 113)) * fade;
      sparkle(x / z, y / z, (.0018f + .0062f * hash(j + 121)) / z, amber * b);
      if (j % 13 == 0)
        sparkle(x / z, y / z, .047f / z, gold * (.28f * b));
    }
  for (int i = 0; i < W * H; i++) {
    V p = screen[i];
    image[3 * i] = channel(p.x);
    image[3 * i + 1] = channel(p.y);
    image[3 * i + 2] = channel(p.z);
  }
}
int main(int argc, char **argv) {
  if (argc < 5)
    return 1;
  W = atoi(argv[2]);
  H = W * 9 / 16;
  screen = (V *)malloc(W * H * sizeof(V));
  pixels = (Sample *)malloc(W * H * sizeof(Sample));
  image = (unsigned char *)malloc(W * H * 3);
  eye = 0;
  focal = H;
  peaks.load(argv[1], "peaks", 2172, 724);
  water.load(argv[1], "moon", 1672, 941);
  makeClouds();
  if (argc == 5) {
    draw(atof(argv[3]));
    FILE *f = fopen(argv[4], "wb");
    if (!f)
      return 2;
    fwrite(image, 3, W * H, f);
    fclose(f);
  } else {
    for (int i = atoi(argv[3]); i < atoi(argv[4]); i++) {
      draw(i / float(atoi(argv[5])));
      if (fwrite(image, 3, W * H, stdout) != size_t(W * H))
        return 1;
    }
  }
}
