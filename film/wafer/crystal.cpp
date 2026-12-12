// 晶界 / Exposure. The shared rasterizer interpolates UVs and a per-face
// reflection angle in Sample::n. Each draw carries material, phase and
// emission.
#include "../form/studio.hpp"

enum Surface { Die, Package, Metal, Trace, Glass, Wall };
const V platinum = {.88f, .94f, 1}, iridium = {.61f, .46f, 1},
        amber = {1, .55f, .19f}, ice = {.29f, .86f, 1};
const V black = {.015f, .011f, .053f};
float now, daylight, fog, flash, horizon, streak, sweep;
V *hdr, *glow, *tmp;
int gw, gh;

// A mask set for two sizes of fabricated part. Red is reflectivity, green
// copper coverage, blue the emissive tracks. Mipmaps tame the fine bus lines.
struct Mask {
  static const int n = 1024;
  V *level[11];
  void rect(int x, int y, int w, int h, V paint) {
    for (int j = y; j < y + h; j++)
      for (int i = x; i < x + w; i++)
        if (i >= 0 && i < n && j >= 0 && j < n)
          level[0][j * n + i] = paint;
  }
  void route(int x, int y, int ex, int ey, int size, V paint) {
    for (int i = 0; i < 4; i++) {
      int a = x, b = y;
      for (int j = 0; j < i; j++) {
        int c = a;
        a = n - 1 - b;
        b = c;
      }
      rect(a - size, b - size, 2 * size + 1, 2 * size + 1, paint);
    }
    if (x != ex || y != ey)
      route(x + (ex > x) - (ex < x), y + (ey > y) - (ey < y), ex, ey, size,
            paint);
  }
  void block(int x, int y, int w, int h, int seed) {
    V foil = {.8f, .07f, 0}, base = {.26f, 0, 0};
    rect(x, y, w, h, foil);
    rect(x + 3, y + 3, w - 6, h - 6, base);
    for (int j = 9; j < h - 9; j += 6)
      for (int i = 9; i < w - 9; i += 29) {
        float a = hash(seed + i * 17 + j * 261);
        rect(x + i, y + j, (int)fminf(23, w - i - 6), 3,
             {.43f + .54f * a, a > .9f ? .6f : 0, 0});
      }
    rect(x + 6, y + 5, w - 12, 4, {.97f, .56f, .23f});
  }
  void build(bool package) {
    V gold = {.86f, 1, .06f}, stripe = {.91f, 0, .22f}, dark = {.08f, 0, 0};
    level[0] = (V *)malloc(n * n * sizeof(V));
    rect(0, 0, n, n, gold);
    rect(7, 7, 1010, 1010, dark);
    rect(14, 14, 996, 996, stripe);
    rect(19, 19, 986, 986, {.19f, 0, 0});
    for (int i = 0; i < 48; i++) {
      int x = 42 + i * 20;
      route(x, 42, x, 42, 7, gold);
      int xx = package ? 257 + i * 11 : 128 + i * 16;
      int y = package ? 246 : 122;
      int elbow = 61 + int(abs(x - 512) * .05f);
      V ink = i % 5 == 1 ? V{1, .36f, 1} : i % 2 ? gold : stripe;
      route(x, 53, x, elbow, 2, ink);
      route(x, elbow, xx, y, 2, ink);
      route(xx, y, xx, y, 3, gold);
    }
    int start = package ? 256 : 132, size = 1024 - 2 * start;
    rect(start, start, size, size, gold);
    rect(start + 7, start + 7, size - 14, size - 14, dark);
    if (package) {
      for (int i = 0; i < 4; i++) {
        block(43, 212 + 152 * i, 92, 139, i);
        block(889, 212 + 152 * i, 92, 139, i + 8);
        block(212 + 152 * i, 43, 139, 92, i + 5);
        block(212 + 152 * i, 889, 139, 92, i + 13);
      }
      for (int i = 0; i < 12; i++) {
        int v = 277 + 9 * i;
        rect(v, v, 1024 - 2 * v, 1024 - 2 * v,
             i % 2 ? dark : V{.48f, .18f, .07f});
      }
    } else {
      for (int i = 0; i < 3; i++) {
        block(152, 152 + 242 * i, 173, 231, i);
        block(699, 152 + 242 * i, 173, 231, i + 8);
      }
      block(339, 152, 344, 136, 18);
      block(339, 735, 344, 136, 42);
      for (int i = 0; i < 4; i++)
        for (int j = 0; j < 5; j++)
          block(339 + i * 88, 306 + j * 86, 80, 76, i * 23 + j * 51);
    }
    for (int k = 1; k <= 10; k++) {
      int stride = n >> k;
      level[k] = (V *)malloc(stride * stride * sizeof(V));
      for (int j = 0; j < stride; j++)
        for (int i = 0; i < stride; i++) {
          V *p = level[k - 1] + 4 * stride * j + 2 * i;
          level[k][j * stride + i] =
              (p[0] + p[1] + p[2 * stride] + p[2 * stride + 1]) * .25f;
        }
    }
  }
  V read(float u, float v, int lod) {
    int side = n >> lod;
    float a = clamp(u * side - .5f, 0, side - 1.001f),
          b = clamp(v * side - .5f, 0, side - 1.001f);
    if (side == 1)
      return level[lod][0];
    V *p = level[lod] + int(b) * side + int(a);
    return mix(mix(p[0], p[1], a - int(a)),
               mix(p[side], p[side + 1], a - int(a)), b - int(b));
  }
} masks[2];

void plane(Frame f, float width, float height, V paint) {
  float a = width * .5f, b = height * .5f;
  float spec = f.z.x * .57f + f.z.y * .94f;
  if (paint.x == Die || paint.x == Package)
    spec = clamp(log2f(820 * fmaxf(.2f, eye - f.origin.z) / (width * focal)), 0,
                 9);
  face({f.at({-a, -b, 0}), {0, 0, spec}}, {f.at({a, -b, 0}), {1, 0, spec}},
       {f.at({a, b, 0}), {1, 1, spec}}, {f.at({-a, b, 0}), {0, 1, spec}},
       paint);
}
void part(Frame f, float w, float h, float thickness, V top,
          V side = {Metal, 0, 0}) {
  V view = V{0, 0, eye} - f.origin;
  int sx = dot(view, f.x) > 0 ? 1 : -1, sy = dot(view, f.y) > 0 ? 1 : -1;
  if (dot(view, f.z) > 0)
    plane(f.move(0, 0, thickness * .5f), w, h, top);
  else
    plane(f.move(0, 0, -thickness * .5f).ry(pi), w, h, side);
  plane(f.move(sx * w * .5f, 0, 0).ry(sx * pi * .5f), thickness, h, side);
  plane(f.move(0, sy * h * .5f, 0).rx(-sy * pi * .5f), w, thickness, side);
}
void halo(Frame f, float radius, float width, float tone, float brightness,
          int segments = 192, float arc = tau) {
  for (int i = 0; i < segments; i++) {
    float a = arc * i / segments, b = arc * (i + 1) / segments;
    face({f.shift(radial(radius, a)).origin, {}},
         {f.shift(radial(radius + width, a)).origin, {}},
         {f.shift(radial(radius + width, b)).origin, {}},
         {f.shift(radial(radius, b)).origin, {}}, {Trace, tone, brightness});
  }
}
float beam(float value, float width) { return 1 / (1 + square(value / width)); }
float fract(float v) { return v - floorf(v); }
void wafer(float t) {
  float turn = ramp(t, .08f, 2.1f), rise = ramp(t, 1.05f, 5.3f),
        zoom = ramp(t, 3.7f, 8.55f);
  daylight = 1 - ramp(t, .18f, 1.24f);
  flash = .55f * beam(t - .86f, .095f) + .86f * beam(t - 8, .085f);
  sweep = .96f - t * 1.54f;
  streak = turn * (1 - zoom) * .29f;
  float angle = 1.08f * turn - .69f * zoom + .18f * sinf(t * 1.4f) * turn;
  float distance = expf(mix(logf(15), logf(.77f), zoom));
  Frame center =
      Frame{}
          .move(4.14f * (1 - ramp(t, .08f, 1.44f)), 0, eye - distance)
          .rz(.18f * turn * sinf(t * 1.53f))
          .rx(-angle)
          .rz(.1f + turn * .4f + t * t * .027f);
  Frame base = center.move(0, 0, -1.55f * rise);
  for (int k = 0; k < 3; k++) {
    halo(base, 3.78f + .04f * k, .023f, k == 0 ? .12f : .7f,
         .53f + turn * .57f);
    if (turn > .23f)
      halo(base.rz(t * (k + 1) * .3f), 4.2f + .73f * k, .019f, .6f,
           .35f + turn * .42f, 120, 4.8f);
  }
  for (int j = -14; j <= 14; j++)
    for (int i = -14; i <= 14; i++) {
      float r = sqrtf(i * i + j * j);
      if (r > 14.38f)
        continue;
      float v = hash(i * 100 + j + 9301);
      float wave = ramp(t, 1.26f + r * .092f, 3.86f + r * .092f);
      float arch = beam(r - 4.3f * (t - 1.22f), 2.4f);
      bool core = !i && !j;
      float a = wave * wave * (.6f + v * 2.45f);
      float lift =
          core ? 1.55f * rise : rise * (v * 1.9f - .96f) + arch * wave * 1.95f;
      Frame die = base.rz(.3f * wave * (v - .5f))
                      .move(i * .252f * (1 + a), j * .252f * (1 + a), lift);
      if (!core)
        die = die.rx(a * (.46f - v))
                  .ry(a * (hash(i * 360 + j) - .5f))
                  .rz(.42f * a);
      float power = 2.8f * arch * turn + (core ? 3.4f * turn : .73f * turn);
      part(die, .244f, .244f, .032f,
           {Die, (i * .034f + j * .062f) + v * .053f, power},
           {Metal, v, power * .36f});
    }
}
void processor(Frame f, float split, float pulse) {
  Frame board = f.move(0, 0, -.52f - 1.52f * split);
  part(board, 7, 7, .39f, {Package, .63f, .75f + pulse}, {Metal, .71f, .13f});
  part(board.move(0, 0, -.25f), 6.91f, 6.91f, .12f, {Metal, .8f, 0},
       {Trace, .75f, .68f});
  for (int i = -10; i <= 10; i++)
    for (int j = -10; j <= 10; j++)
      part(board.move(i * .31f, j * .31f, -.387f), .14f, .14f, .17f,
           {Metal, 1, 0}, {Metal, .9f, 0});
  Frame inter = f.move(0, 0, -.158f - .42f * split);
  part(inter, 4.74f, 4.74f, .22f, {Die, -.08f, .37f + pulse},
       {Metal, .86f, .2f});
  for (int side = 0; side < 4; side++) {
    for (int n = -9; n <= 9; n++) {
      Frame pin = board.rz(side * pi / 2).move(n * .225f, 2.29f, .27f);
      part(pin, .091f, .091f, .16f, {Metal, 1, 0}, {Metal, .96f, .22f});
      if (split > .001f) {
        float gap = split * 1.1f;
        plane(pin.move(0, 0, .076f + gap * .5f).rx(pi * .5f), .022f, gap,
              {Trace, .8f, split * (.32f + .47f * hash(n))});
      }
    }
    for (int j = -1; j <= 1; j++) {
      Frame cache = board.rz(side * pi / 2)
                        .move(j * 1.32f, 2.86f,
                              .36f + split * (.74f + .5f * cosf(now * 2 + j)));
      part(cache, 1.21f, .79f, .265f, {Die, j * .19f, .7f}, {Metal, .55f, .1f});
    }
  }
  Frame core = f.move(0, 0, .17f + split * .56f);
  part(core, 3.84f, 3.84f, .36f, {Package, .95f, pulse + 1.55f},
       {Metal, .79f, .2f});
  part(core.move(0, 0, .21f), 3.76f, 3.76f, .076f, {Die, .09f, pulse + 1},
       {Trace, .89f, .92f + pulse});
  Frame cap = f.move(0, 0, .54f + split * 1.85f);
  part(cap, 3.14f, 3.14f, .19f, {Package, 1, pulse + .64f},
       {Metal, .92f, .12f});
  part(cap.move(0, 0, .123f), 1.69f, 1.69f, .085f, {Die, -.24f, pulse + .68f},
       {Trace, .13f, .7f});
  if (split > .01f) {
    for (int k = 0; k < 6; k++) {
      Frame side = f.rz(k * pi / 3 + now * .5f);
      halo(side, 5.7f + k * .052f, .014f, k % 2 ? .15f : .94f,
           split * (.38f + .42f * sinf(3 * now + k)), 120, pi * 1.3f);
    }
  }
}
void strata(float t) {
  float climb = ramp(t, 0, 4.6f), dive = ramp(t, 5.27f, 8.5f);
  float aperture = ramp(t, .38f, 3.4f);
  streak = .41f + .27f * sinf(2 * t);
  flash = .86f * beam(t, .085f) + 1.4f * beam(t - 8, .1f);
  float distance = mix(11.5f, 14.8f, climb) - dive * 12.2f;
  Frame stack = Frame{}
                    .move(0, 0, eye - distance)
                    .rz(.32f - .72f * climb + .54f * dive)
                    .rx(-.32f - 1.12f * climb + .25f * sinf(1.02f * t) * climb)
                    .rz(.76f + t * .49f + .86f * dive);
  processor(stack, aperture, beam(t - 4, .24f) * 3 + .37f * sinf(5 * t));
}

// The die floor becomes a canyon. Moving the world relative to a rolling
// camera keeps all lanes and gantries registered to one continuous grid.
void canyon(float t) {
  float end = ramp(t, 6.4f, 10);
  float travel = t * 9.1f + t * t * .31f;
  float roll =
      .245f * sinf(1.24f * t) - .45f * sinf(2.1f + t * .68f) + end * tau;
  float pitch = -.152f - .073f * sinf(1.63f * t) + .25f * end;
  Frame world = Frame{}.move(0, 0, eye).rz(roll).rx(pitch).move(
      .72f * sinf(t * 1.38f), -1.4f - .62f * sinf(1.33f * t), travel);
  horizon = .3f * sinf(t);
  fog = .026f;
  streak = .61f;
  flash = 1.4f * beam(t, .1f) + 1.42f * beam(t - 10, .19f);
  for (int i = 0; i < 49; i++) {
    float z = -4.f * i;
    float d = -z - travel;
    if (d < -7 || d > 77)
      continue;
    Frame lane = world.move(0, 0, z);
    part(lane.move(0, -.12f, 0).rx(-pi * .5f), 6, 4, .22f, {Wall, .12f, 0});
    for (int side = -1; side <= 1; side += 2) {
      for (int k = 0; k < 4; k++) {
        int index = 3003 * i + k * 43 + side * 355;
        float seed = hash(index), w = 2.9f,
              height = (1.21f + seed * 7.8f) * (k + .82f) * .59f;
        float x = (4.41f + k * 3.05f) * side;
        Frame block = lane.move(x, height * .5f, 0);
        part(block.rx(-pi * .5f), w, 3.88f, height, {Die, seed, .62f},
             {Wall, seed, .51f});
        for (int n = 0; n < 5; n++) {
          float bright = hash(index + n * 28);
          float y = height * (.42f - n * .19f);
          part(block.move(0, y, 0), w + .02f, .026f + .08f * bright, 3.9f,
               {Trace, seed, bright}, {Trace, seed, bright});
        }
        if (seed > .6f) {
          float h = .28f + seed * .9f;
          part(block.move(0, height * .5f + h * .5f, 0).rx(-pi * .5f), 2.1f,
               2.35f, h, {Package, .3f, .5f}, {Glass, .4f, .3f});
          part(block.move(0, height * .5f + h + 1.4f, 0), .017f, 2.8f, .017f,
               {Trace, .75f, .68f}, {Trace, .45f, .87f});
        }
      }
      for (int n = 0; n < 11; n++) {
        float x = side * (.235f + n * .233f);
        float glowWave = beam(
            fract((z + travel * 1.4f) / 39 + hash(n + side * 41)) - .5f, .1f);
        float hue = n % 3 == 0 ? .91f : .14f;
        plane(lane.move(x, .015f, 0).rx(-pi * .5f), n % 3 == 1 ? .12f : .037f,
              4, {Trace, hue, .28f + glowWave * 1.49f});
      }
    }
    if (i % 4 == 1) {
      Frame portal = lane.move(0, 1.48f, 0).rz(.15f * i);
      for (int k = 0; k < 5; k++)
        halo(portal.move(0, 0, .15f * k), 3.1f + .08f * k,
             k == 2 ? .095f : .028f, k == 2 ? .93f : .23f, 1.45f - .11f * k, 96,
             k == 2 ? tau : 5.54f);
    }
  }
}

const char *glyphs[] = {
    "111111100001000001000001111111100000100000100000111111",
    "111111100001100001100001100001100001100001100001111111",
    "111111100001000001000001111111100000100000100000111111",
    "111111000001000001000010000100001000001000001000001000"};
void constellation(float t) {
  float gather = ramp(t, .15f, 3.25f), close = ramp(t, 5.5f, 6.47f);
  flash = 1.42f * beam(t, .19f) + 1.12f * beam(t - 6.5f, .155f);
  streak = .61f;
  float angle = 1.34f * (1 - gather) - .12f + .05f * (t - 3.5f);
  Frame title = Frame{}
                    .move(0, 0, 3.9f * (1 - gather) + close * 5)
                    .ry(angle)
                    .rx(.72f * (1 - gather) - .05f)
                    .rz((gather - 1) * .69f + close * 1.68f);
  float step = .173f * (1 - .96f * close);
  for (int c = 0; c < 4; c++)
    for (int k = 0; k < 54; k++) {
      if (glyphs[c][k] == '0')
        continue;
      for (int j = 0; j < 3; j++)
        for (int i = 0; i < 3; i++) {
          int seed = c * 2000 + k * 11 + j * 3 + i;
          float a = hash(seed), b = hash(seed + 29123), r = hash(seed - 4612);
          float x = (c * 23 + k % 6 * 3 + i - 43) * step,
                y = (13 - k / 6 * 3 - j) * step;
          float spread = (1 - gather) * (1 + 6 * a) + close * (1 - close) * 8;
          V offset = {cosf(r * tau + t) * spread, sinf(r * tau + t) * spread,
                      (b - .36f) * spread * 5};
          Frame voxel = title.move(x, y, .06f * a)
                            .shift(offset)
                            .rx(a * spread)
                            .ry(b * spread);
          float pulse = beam(x - 7 * (t - 4.47f), 1.05f);
          part(voxel, step * .928f, step * .93f, step * 4,
               {Die, -.1f + x * .041f + y * .21f, a + 1.47f + pulse * 4},
               {Metal, a, .45f});
        }
    }
}
void finish(float t) {
  flash = 1.12f * beam(t, .155f);
  daylight = ramp(t, -.06f, 1.57f);
  float settle = ramp(t, 0, 3.44f);
  Frame chip = Frame{}
                   .move(4.06f * settle, .27f * settle, 4.7f - 6.1f * settle)
                   .rz(.14f * settle)
                   .rx(-1.43f + .75f * settle)
                   .rz(.62f + 2.62f * settle);
  processor(chip, 0, 1.7f * (1 - settle));
}

V foil(float phase) {
  static const V stops[] = {
      {.15f, .11f, .53f}, {.48f, .25f, .94f}, {.83f, .72f, 1},
      {.25f, .56f, 1},    {.32f, .95f, 1},    {1, .76f, .49f},
      {.95f, .51f, .83f}, {.4f, .23f, .98f},  {.15f, .11f, .53f}};
  float shift = fract(phase) * 8;
  int i = int(shift);
  return mix(stops[i], stops[i + 1], shift - i);
}
V shade(Sample p, float x, float y) {
  float d = 1 / p.depth;
  V uv = p.n * d;
  float u = uv.x, v = uv.y, angle = uv.z;
  int mat = int(p.color.x);
  float tint = p.color.y, light = p.color.z;
  float edge = fminf(fminf(u, 1 - u), fminf(v, 1 - v));
  float rim = 1 - ramp(edge, 0, .017f);
  float window = .54f * x + .88f * y - .72f * cosf(now * .93f);
  V lit;
  if (mat == Die || mat == Package) {
    float phase = .35f + tint + .22f * window + .036f * now + .04f * (u + v);
    V prism = foil(phase);
    int mip = int(angle);
    V texture = mix(masks[mat].read(u, v, mip), masks[mat].read(u, v, mip + 1),
                    angle - mip);
    float gloss = beam(window + .24f, .115f) + beam(window - .4f, .022f) * .69f;
    float exposure = .38f + daylight * .92f + .58f * gloss;
    V silicon = prism * (exposure + .13f * light) +
                platinum * (.28f * gloss + .12f * daylight);
    if (mat == Package)
      silicon = iridium * (.16f + gloss * .67f) + ice * .085f;
    V metal = mix(amber, platinum, .36f + gloss * .28f) *
              (.68f + .42f * gloss + light * .15f);
    lit = mix(silicon, metal, texture.y) * texture.x +
          prism * (.07f + .35f * rim) +
          mix(ice, amber, texture.y) * ((.21f + light) * texture.z) +
          platinum * (.49f * rim);
    if (now < 8)
      lit = lit + ice * (beam(x * .58f - y - sweep, .036f) * 1.31f);
    if (now >= 26 && now < 32.5f)
      lit = lit + prism * (.25f + .11f * light);
  } else if (mat == Trace) {
    lit = (tint > .69f ? V{1, .5f, .17f} : mix(ice, iridium, tint * 1.48f)) *
          (light * 1.46f);
  } else if (mat == Wall || mat == Glass) {
    float gridU = fract(u * 14), gridV = fract(v * 27);
    float lane = gridU < .11f || gridV < .056f ? .18f : .021f;
    float windows =
        hash(int(u * 14) * 19 + int(v * 27) * 341 + int(tint * 114)) > .74f &&
                gridV > .55f && gridU > .27f
            ? .8f
            : .05f;
    lit =
        mix(iridium, ice, tint) * (.07f + lane + windows * light + rim * .25f) +
        amber * (.21f * rim);
  } else {
    float stripe = angle - .42f * x - .31f * y - .52f * sinf(now * 1.34f);
    float value = .093f + .47f * beam(stripe, .21f) +
                  .76f * beam(stripe + .48f, .057f) + .16f * fract(10 * v);
    lit = mix(V{.42f, .49f, 1}, V{1, .62f, .37f}, tint) *
              (value + .17f * daylight + light * .2f) +
          platinum * (rim * .55f + .12f * beam(u - .69f, .08f));
  }
  if (fog > 0)
    lit = mix(lit, V{.19f, .18f, .53f}, 1 - expf(-fog * d));
  return lit;
}
// Separable bloom in quarter resolution, followed by an anamorphic streak.
void blur(V *input, V *output, int stride, int count, int radius) {
  int lines = gw * gh / count;
  for (int line = 0; line < lines; line++) {
    int start = stride == 1 ? line * gw : line;
    V sum = {};
    for (int j = -radius; j <= radius; j++)
      sum = sum + input[start + (j < 0 ? 0 : j) * stride];
    for (int j = 0; j < count; j++) {
      output[start + j * stride] = sum * (1.f / (radius * 2 + 1));
      sum =
          sum - input[start + (j < radius ? 0 : j - radius) * stride] +
          input[start + (j + radius + 1 >= count ? count - 1 : j + radius + 1) *
                            stride];
    }
  }
}
void expose() {
  memset(glow, 0, gw * gh * sizeof(V));
  float offset = sinf(now * .67f) * .55f;
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int k = j * W + i;
      float x = (i - W * .5f) / H, y = (H * .5f - j) / H;
      Sample p = pixels[k];
      V value;
      if (p.depth > 0)
        value = shade(p, x, y);
      else {
        float mist = beam(x - offset, .33f) * beam(y - x * .32f, .38f);
        V sky = black + V{.096f, .044f, .27f} * mist +
                V{.04f, .091f, .24f} * beam(y + horizon, .17f);
        float shade = beam((x - .41f) * 1.58f, .36f) * beam(y + .324f, .063f);
        V studio = {.973f - .027f * x, .975f - .014f * x, .998f};
        studio =
            studio - V{.27f, .255f, .13f} * shade + iridium * (shade * .029f);
        value = mix(sky, studio, daylight);
      }
      float flare =
          streak * beam(y - .1f * horizon, .006f) * beam(x - offset, .35f);
      value = value + ice * flare;
      hdr[k] = value;
      float bright = fmaxf(fmaxf(value.x, value.y), value.z);
      int g = j / 4 * gw + i / 4;
      glow[g] = glow[g] + value * (clamp((bright - .45f) * 1.68f) * .0625f *
                                   (1 - .9f * daylight));
    }
  int radius = H / 260 + 1;
  blur(glow, tmp, 1, gw, radius);
  blur(tmp, glow, gw, gh, radius);
  blur(glow, tmp, 1, gw, radius + 1);
  blur(tmp, glow, gw, gh, radius + 1);
  blur(glow, tmp, 1, gw, gw / 7);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int k = j * W + i;
      int g = j / 4 * gw + i / 4;
      float grain = (hash(k) - .5f) * .014f;
      float soft = flash * (.91f + .13f * cosf((j - H * .49f) / H * 5)) + grain;
      V c = hdr[k] + glow[g] * .53f + tmp[g] * .29f + platinum * soft;
      image[k * 3] = channel(c.x);
      image[k * 3 + 1] = channel(c.y);
      image[k * 3 + 2] = channel(c.z);
    }
}
void render(float time, FILE *file) {
  now = time;
  daylight = fog = flash = streak = horizon = 0;
  memset(pixels, 0, W * H * sizeof(Sample));
  if (now < 8)
    wafer(now);
  else if (now < 16)
    strata(now - 8);
  else if (now < 26)
    canyon(now - 16);
  else if (now < 32.5f)
    constellation(now - 26);
  else
    finish(now - 32.5f);
  expose();
  fwrite(image, 3, W * H, file);
}
int main(int argc, char **argv) {
  if (argc != 5 && argc != 6)
    return 1;
  W = atoi(argv[2]);
  H = W * 9 / 16;
  gw = (W + 3) / 4;
  gh = (H + 3) / 4;
  eye = 15;
  focal = 1.5f * H;
  masks[0].build(false);
  masks[1].build(true);
  pixels = (Sample *)malloc(W * H * sizeof(Sample));
  hdr = (V *)malloc(W * H * sizeof(V));
  glow = (V *)malloc(gw * gh * sizeof(V));
  tmp = (V *)malloc(gw * gh * sizeof(V));
  image = (unsigned char *)malloc(W * H * 3);
  if (argc == 5) {
    FILE *file = fopen(argv[4], "wb");
    if (!file)
      return 1;
    render(atof(argv[3]), file);
    return fclose(file) != 0;
  }
  for (int i = atoi(argv[3]); i < atoi(argv[4]); i++)
    render(i / float(atoi(argv[5])), stdout);
  return ferror(stdout);
}
