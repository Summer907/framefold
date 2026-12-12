#pragma once
#include "space.hpp"
struct Tower {
  V p, radial, col;
  float height, width, k, delay;
};
Tower buildings[2900];
int nr = 0;
V palette(float f) {
  return f < .17f   ? gold
         : f < .28f ? pink
         : f < .48f ? violet
         : f < .76f ? cyan
                    : aqua;
}
void survey() {
  if (nr)
    return;
  RNG rd{541936};
  for (int r = 73; r < 294; r += 10) {
    int count = int(tau * r / 10);
    for (int i = 0; i < count; i++) {
      V a = polar((i + .45f) * tau / count);
      V p = a * r;
      float closest = 1000;
      for (int n = 0; n <= 125; n++)
        closest = fminf(closest, mag(track(3 + n * .17f) - p));
      if (closest < 20 || abs(r - 210) < 18 || rd() < .04f)
        continue;
      float h = rd(), k = rd();
      float high = (6 + 75 * h * h * h) * (1 - .55f * ease(140, 70, r)) *
                   (.24f + .76f * ease(20, 56, closest));
      buildings[nr++] = {p, a, palette(rd()), high, 2.5f + 2 * rd(), k, rd()};
    }
  }
}
float reach(float dist) { return 1 / (1 + sq(fmaxf(0, dist - 15) * .0069f)); }
void metropolis() {
  survey();
  float taper = mix(1, .23f, ease(20, 26, t));
  for (int n = 0; n < nr; n++) {
    const Tower &b = buildings[n];
    float rise = ease(4.55f + b.delay * 2.4f, 7.23f + b.delay * 2.4f, t) *
                 ease(41.3f, 37.2f + b.delay, t);
    if (rise <= 0)
      continue;
    float h = b.height * rise * taper * (.96f + .04f * cosf(5 * t + 8 * b.k));
    V p = b.p, u = b.radial * b.width, v = rightOf(u), y = up * h;
    V q = lens.view(p + y * .5f);
    float pad = h * .62f + 10;
    if (q.z < -pad || fabsf(q.x) > .78f * q.z + pad ||
        fabsf(q.y) > .45f * q.z + pad)
      continue;
    float vis = reach(q.z) * rise;
    float flash = .4f + .6f * sq(cosf(t * pi * 2 - b.k * 2.4f));
    V glass = mix(V{.002, .005, .017}, V{.017, .022, .059}, b.k);
    V lamps = b.col * (vis * (.19f + .61f * b.k) * (.5f + flash));
    V wall = fog(glass + b.col * (.011f * rise), q.z);
    box(p + y * .5f, u, v, y * .5f, wall, wall * 1.1f + lamps * .045f);
    if (vis < .06f)
      continue;
    float edge = dp(lens.pos - p, u) > 0 ? 1 : -1;
    float front = dp(lens.pos - p, v) > 0 ? 1 : -1;
    V corner = p + u * edge + v * front;
    wire(corner, corner + y, lamps * .41f);
    wire(p + y - u - v, p + y + u - v, lamps * .6f);
    wire(p + y + u - v, p + y + u + v, lamps * .6f);
    if (b.k > .84f) {
      V tip = p + y + up * (8 * rise * taper);
      wire(p + y, tip, cream * .32f);
      lightAt(tip, .25f, lamps * 3);
    }
    if (q.z > 245 || rise < .02f)
      continue;
    // A perimeter of solder pads and vertical channels wraps the die.
    box(p + y, u * .84f, v * .84f, up * (.45f * rise), glass * .53f,
        wall * 1.3f);
    V padColor = mix(lamps, cream * vis, .39f);
    for (int side = 0; side < 2; side++) {
      V a = side ? v : u, bias = side ? u * edge : v * front;
      V o = p + bias * 1.005f;
      wire(o + y * .925f - a, o + y * .925f + a, lamps * 1.34f);
      wire(o + y * .89f - a, o + y * .89f + a, lamps * .5f);
      if (q.z > 139 || h < 1.3f)
        continue;
      for (int k = -4; k <= 4; k++) {
        V d = o + a * (k * .20f);
        float lo = hash(n * 8, k) * .6f;
        float hi = .82f - .18f * hash(n, k);
        float jolt = fract(t * .72f + b.k + k * .3f);
        V shade = padColor * (.18f + .38f * sq(cosf(k)));
        wire(d, d + y * .84f, shade * .32f);
        wire(d + y * lo, d + y * hi, shade);
        wire(d + y * .84f * jolt, d + y * (.84f * jolt + .055f), lamps * 1.85f);
        if (q.z < 83) {
          V grating = d + y * .97f;
          panel(grating, a * .048f, y * .024f, padColor * .45f);
          for (int m = 0; m < 13; m++) {
            if (hash(n * 216 + k * 11, m) < .46f)
              continue;
            V m0 = d + y * (.04f + m * .060f);
            wire(m0 - a * .055f, m0 + a * .055f,
                 lamps * (.35f + 1.7f * hash(k, m)));
          }
        }
      }
    }
  }
}
void core() {
  // Square multi-level die and four rows of bonded gold wires.
  float k = window(t, 6, 11, 36.15, 39.25);
  if (k < .001f)
    return;
  V u = polar(1.22f), v = rightOf(u);
  V base{.007, .017, .045}, copper{.73, .19, .042};
  float top = 0;
  for (int n = 0; n < 6; n++) {
    float width = 49 - n * 3.6f, h = (n % 2 ? 1.95f : 3.8f) * k;
    V p = up * (top + .5f * h);
    box(p, u * width, v * width, up * (h * .49f), n % 2 ? base : copper * .078f,
        base * (n % 2 ? 2 : 1));
    top += h;
    for (int i = 0; i < 4; i++) {
      V s = Rotation(i * pi / 2).y(u), r = rightOf(s);
      V a = up * top + s * width;
      wire(a - r * width, a + r * width, n % 2 ? gold : cyan, k);
      for (int j = -22; j <= 22; j++) {
        V pin = a + r * (width * (j / 23.f));
        wire(pin, pin - up * (h * .8f), n % 2 ? cyan : cream, k);
        for (int m = -2; m <= 2; m++) {
          V d = pin + r * (m * width / 127.f);
          V sideColor = hash(j + 3 * n, m + i) > .27f ? gold : cyan;
          wire(d, d - up * (h * .86f), sideColor,
               k * (.1f + .72f * hash(j + 2 * i, m + 31)));
        }
        wire(pin, pin - s * .64f, cream, k);
      }
    }
  }
  V mid = up * (top + .1f);
  panel(mid, u * 25, v * 25, V{.008, .024, .071});
  for (int n = 0; n < 4; n++) {
    V a = Rotation(n * pi / 2).y(u), b = rightOf(a);
    for (int j = 0; j < 52; j++) {
      float q = (j - 25.5f) / 27;
      V start = mid + a * 27 + b * (q * 26),
        end = a * 47 + b * (q * 45) + up * (3.6f * k);
      V col = mix(gold, white, .5f + .44f * cosf(j * 5 + t * 3)) * k;
      V prev = start;
      for (int s = 1; s <= 10; s++) {
        V p = bez(start, start + a * 6 + up * (9 * k), end + up * (14 * k), end,
                  s * .1f);
        wire(prev, p, col, .63f);
        prev = p;
      }
      V route = mid + a * (9 + hash(j, n) * 10) + b * (q * 21);
      wire(start, route, cyan, .63f * k);
      wire(route, route - a * 3, gold, k);
    }
    for (int i = 0; i < 6; i++) {
      float r = 22 - i * 1.65f;
      wire(mid + a * r + b * r, mid + a * r - b * r, i % 2 ? cyan : gold,
           1.3f * k);
    }
  }
}

void crossing() {
  // Suspended radial contacts accumulate into a revolving resonator.
  float fade = window(t, 5.7, 8.3, 18.7, 23.8);
  if (!fade)
    return;
  for (int i = 0; i < 30; i++) {
    float beat = i / 29.f;
    float when = 9.7f + beat * 5.3f;
    V centre = track(when) + up * 5;
    V a = polar(travel(when)), axis = rightOf(a);
    float z = lens.view(centre).z;
    if (z < -25)
      continue;
    float r = 15.3f + 2.6f * cosf(7 * beat);
    float bright = reach(z) * fade;
    V hue = mix(cyan, pink, ease(.19, .78, beat));
    V glint = mix(hue, cream, .23f + .21f * sinf(13 * beat + 4 * t));
    int n = 96;
    for (int j = 0; j < n; j++) {
      float v = j * tau / n + 3 * beat + t * (.5f + beat * .4f);
      V radial = a * cosf(v) + up * sinf(v),
        next = a * cosf(v + tau / n) + up * sinf(v + tau / n);
      if (centre.y + radial.y * r < -.65f)
        continue;
      V p = centre + radial * r, q = centre + next * r;
      float pulse = 1 + 2.2f * sq(sq(cosf(3 * v - 16 * beat + 3 * t)));
      wire(p, q, glint, pulse * bright);
      if ((i % 4) == 0) {
        V o = (p + q) * .5f;
        float len = j % 4 == 0 ? 4 : 1.32f;
        face(p, q, q + next * len, p + radial * len,
             mix(V{.003, .008, .025}, glint, .125f * bright));
        wire(p, p + radial * len, hue, bright * pulse);
        wire(p + radial * len, q + next * len, cream, .63f * bright);
        if (j % 4 == 0)
          lightAt(o + radial * len, .31f, hue * (bright * 3));
      } else if (j % 5 < 3) {
        wire(p + radial * .24f, q + next * .24f, hue, .71f * bright);
      }
    }
  }
}
void keyboard() {
  float rise = window(t, 10, 15, 24, 29);
  if (!rise)
    return;
  for (int i = 0; i < 98; i++) {
    float f = i / 97.f, at = 15.05f + f * 7.1f;
    V p = track(at), tangent = unit(track(at + .02f) - track(at - .02f)),
      normal = rightOf(tangent);
    float z = lens.view(p).z;
    if (z < -40)
      continue;
    for (int k = -1; k <= 1; k += 2) {
      float phase = t * 6.283f - i * .35f + k * 2;
      float wave = .5f + .5f * cosf(phase);
      float height = (4 + wave * 14 + 6 * sq(sinf(i * 1.781f))) * rise;
      V col = mix(k < 0 ? cyan : pink, gold, .65f * wave) * rise;
      V loc = p + normal * (k * (14 + f * 7));
      float power = reach(z);
      V pale = mix(V{.002, .003, .014}, col, .014f * power);
      box(loc + up * (height * .5f), normal * 2, tangent * .88f,
          up * (height * .5f), pale, pale * 3.7f + col * .12f);
      V key = loc - normal * (k * 2.03f);
      wire(key, key + up * height, col, 1.1f * power);
      for (int m = -4; m <= 4; m++) {
        V toe = key + tangent * (.196f * m);
        wire(toe, toe + up * height, col, power * (m % 3 == 0 ? .35f : .119f));
        wire(toe + up * height, toe + up * height * .91f, cream, power * rise);
      }
      V foot = p + normal * (k * 6);
      wire(foot, key, col, power * .76f);
      wire(key + up * height, key + normal * (k * 4) + up * height, cream,
           power * rise);
      for (int h = 1; h < 10; h++) {
        V point = key + up * (height * h * .1f);
        wire(point - tangent * .76f, point + tangent * .76f, col, power);
      }
      if ((i % 7) % 4 != 2) {
        V pipe = loc + normal * (k * 4) + tangent;
        box(pipe + up * height * .62f, normal * 1.1f, tangent * .6f,
            up * height * .62f, dark, dark * 3);
        wire(pipe + up * height * 1.24f, pipe + up * height * 1.6f, col,
             power * 2);
      }
      lightAt(key + up * height, .29f, col * (power * 2));
    }
  }
}
void stream() {
  float gain = window(t, 3.28, 3.8, 24.3, 26.1);
  if (!gain)
    return;
  V pos = beacon(t);
  RNG rd{73119};
  // Laminar bundles cross and separate behind the moving point of contact.
  for (int n = 0; n < 63; n++) {
    V col = n < 6    ? white
            : n < 26 ? mix(gold, pink, rd())
                     : mix(cyan, violet, rd());
    float phase = rd() * tau, size = .15f + rd() * rd() * 2.62f,
          speed = rd() * 3 + 1;
    V prev = pos;
    for (int i = 1; i <= 126; i++) {
      float d = i * .012f;
      float when = t - d;
      if (when < 3.34f)
        break;
      V p = beacon(when);
      float amp = size * ease(0, .68f, d);
      p += polar(travel(when)) * (amp * cosf(phase + speed * d * 2 + t)) +
           up * (amp * sinf(phase + speed * d * 2 + t));
      float energy = gain * sq(1 - i / 128.f);
      wire(prev, p, col, (n < 6 ? 1.33f : .62f) * energy);
      if (n % 3 == 2)
        wire({prev.x, .07f, prev.z}, {p.x, .07f, p.z}, col, .18f * energy);
      prev = p;
    }
  }
  lightAt(pos, 1.14f, white * 6 * gain);
  lightAt(pos, 3.6f, gold * gain);
  V screen = lens.screen(pos);
  if (screen.z > 0 && screen.x >= 0 && screen.x < 1919 && screen.y >= 0 &&
      screen.y < 1079) {
    if (depth[int(screen.x * px) + W * int(screen.y * px)] * screen.z <
        1.06f * px) {
      float size = 86 + 26 * throb(t);
      star(screen, size, cream * gain, 1.6f * t);
      spark(screen, 271, tangerine * (.13f * gain));
      for (int i = 0; i < 2; i++)
        line(screen - X * (size * (i + 1)), screen + X * (size * (i + 1)),
             gold * gain);
    }
  }
  for (int i = 0; i < 970; i++) {
    float lag = rd() * 1.37f, dt = t - lag;
    if (dt < 3.3f)
      continue;
    V p = beacon(dt) + V{rd.n(), rd.n(), rd.n()} * ((lag + .11f) * 5.58f);
    lightAt(p, .016f + .058f * rd(), mix(gold, cyan, rd()) * (gain * 2 * rd()));
  }
}
void traces() {
  // A continuous fan of etched connections marks the turn towards the die.
  for (int j = -12; j <= 12; j++) {
    V prev{};
    for (int i = 0; i <= 320; i++) {
      float at = 4 + i * .0625f;
      V p = track(at);
      V side = rightOf(unit(track(at + .03f) - track(at - .03f)));
      p += side * (.915f * j) + up * .056f;
      float z = lens.view(p).z;
      if (i && z > 0) {
        float wave = .5f + .5f * sinf((at - t) * 11 + j * .37f);
        float h = ease(4, 5.8f, t) * ease(39, 35, t) * reach(z);
        wire(prev, p, abs(j) % 4 == 0 ? cyan : gold, h * (.14f + wave * .51f));
      }
      prev = p;
    }
  }
}
void district() {
  if (city > 0)
    metropolis();
  core();
  traces();
  keyboard();
  crossing();
  stream();
  RNG g{91232};
  for (int i = 0; i < 7700; i++) {
    V p = polar(tau * g()) * (sqrtf(g()) * 370);
    p.y = 4 + g() * 198 + 7 * sinf(2 * g() + .51f * t);
    float r = .023f + g() * .23f;
    V q = lens.view(p);
    if (q.z > 2)
      lightAt(p, r,
              (i % 2 ? aqua : cream) *
                  ((.2f + .8f * sq(cosf(i * 3.7f + t * 1.8f))) * night * .72f),
              .43f, 6);
  }
}
