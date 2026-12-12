#pragma once
#include "../silk/light.hpp"
// Right-handed stage. A groove is a circle in XZ, and Y is the height
// above the stylus contact plane. All shots share this coordinate system.
const V up{0, 1, 0}, X{1, 0, 0}, Z{0, 0, 1}, zero{}, porcelain{.99, .915, .747},
    dark{.005, .007, .021}, cyan{.009, .64, 1}, aqua{.013, 1, .73},
    violet{.235, .065, 1}, iris{.57, .2, 1}, pink{1, .026, .23},
    tangerine{1, .133, .026};
float dp(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float mag(V p) { return sqrtf(dp(p, p)); }
V unit(V p) { return p * (1.f / fmaxf(1e-6, mag(p))); }
V polar(float angle) { return {cosf(angle), 0, -sinf(angle)}; }
V rightOf(V v) { return {-v.z, 0, v.x}; }
float span(float a, float b, float t) { return mix(a, b, sat(t)); }
float window(float t, float a, float b, float c, float d) {
  return ease(a, b, t) * ease(d, c, t);
}
float ramp(float t, float d) {
  return t <= 0 ? 0 : t < d ? t * t * .5f / d : t - .5f * d;
}
float travel(float t) {
  return .167f * (ramp(t - 3.47f, 1.36f) - ramp(t - 16.4f, 5.2f));
}
V track(float t) { return polar(travel(t)) * (210 * (1 - ease(15.7f, 25, t))); }
float swell(float t) { return .5f + .5f * cosf(tau * t * 2); }
float throb(float t) { return expf(-7 * fract(2 * t)); }
float altitude(float t) {
  return 2.7f + 1.35f * sinf(2.3f * t) + 2 * ease(16, 18, t) +
         14 * ease(19.45, 22, t) + 9 * window(t, 19.5, 22, 22.5, 24.7);
}
V beacon(float t) {
  V dir = polar(travel(t));
  return track(t) +
         up * ((altitude(t) + 1.9f * ease(23, 25, t)) * ease(3.32, 5.2, t)) +
         dir * ((3.3f * sinf(t * 2.07f) + 1.3f * sinf(4 * t)) *
                window(t, 5, 7, 16, 19));
}
struct Lens {
  V pos, fwd, side, down, focus;
  float d, roll, angle, tilt, f = 1280;
  V view(V p) const {
    V v = p - pos;
    return {dp(side, v), dp(down, v), dp(fwd, v)};
  }
  V project(V p) const {
    return {960 + f * p.x / p.z, 540 + f * p.y / p.z, p.z};
  }
  V screen(V p) const { return project(view(p)); }
  void place() {
    float c = cosf(angle), s = sinf(angle), p = cosf(tilt), q = sinf(tilt);
    fwd = {s * p, -q, -c * p};
    V u{c, 0, s}, v{-s * q, -p, c * q};
    side = u * cosf(roll) + v * sinf(roll);
    down = v * cosf(roll) - u * sinf(roll);
    pos = focus - fwd * d;
  }
} lens;
float t, night, city, flower;
bool label;
void conduct(float now, bool cover) {
  t = now;
  label = cover;
  night = window(t, 3.4, 6.8, 38.5, 43.6);
  city = window(t, 4.1, 7.9, 36.8, 41.4);
  flower = window(t, 24.3, 27.6, 38.8, 42.7);
  float a = travel(t);
  float fly = window(t, 4.55, 6.8, 19, 25.2);
  float pitch = ease(1.27, 6.36, t);
  float enter = ease(1.1, 4.42, t), arrive = ease(20, 26, t),
        show = ease(24, 32.8, t), tail = ease(37.1, 43.6, t);
  float inward =
      atan2f(fmaxf(0, (mag(track(t - .02f)) - mag(track(t + .02f))) / .04f),
             fmaxf(.01f, mag(track(t)) * (travel(t + .02f) - travel(t - .02f)) /
                             .04f));
  inward = mix(inward, pi * .5, ease(21.5, 22, t));
  float bend = -a - inward;
  lens.angle = bend - .76f * window(t, 1.5, 4.6, 5, 7.1) +
               .045f * fly * sinf(1.32f * t) - .085f * fly +
               .48f * ease(21.9, 27.3, t) + 3.95f * ease(25, 40, t) +
               1.03f * ease(37, 44, t);
  lens.tilt = mix(pi * .5f, .137f, pitch) +
              (.09f * sinf(1.08f * t) + .03f) * fly + .42f * ease(14, 16.7, t) -
              .5f * ease(17.5, 21.1, t) + .34f * ease(21, 25.2, t) -
              .58f * ease(25, 30.5, t) + .42f * ease(30.7, 35, t) +
              1.22f * ease(34.2, 41.8, t);
  lens.tilt = mix(lens.tilt, 1.38f, tail);
  lens.roll =
      fly * (.13f * sinf(1.25f * t) + 1.06f * window(t, 9, 11.7, 11.75, 14.9) -
             .41f * window(t, 15.5, 17.3, 18, 21.8)) +
      .125f * sinf(.73f * t) * window(t, 23, 27, 34, 40) + .04f * tail;
  lens.d = expf(logf(847.f) + (logf(27.f) - logf(847.f)) * ease(.93, 6.73, t)) +
           fly * (3.4f * sinf(1.83f * t) + 11 * window(t, 14, 16.2, 16.7, 19)) +
           88 * ease(19, 25.4, t) + 88 * ease(24.8, 30.4, t) -
           47 * ease(30.6, 33.4, t) + 105 * ease(33.45, 38.8, t) + 622 * tail;
  lens.focus = mix(V{-136, 0, 0}, track(t), enter);
  lens.focus.y =
      ease(3.32, 6.1, t) *
          (2.5f + fly * (.45f * sinf(2.3f * t) + 2 * ease(16, 18, t))) +
      14 * arrive + 17 * window(t, 19.5, 22.5, 22.6, 26) + 75 * show +
      9 * ease(32, 35, t);
  lens.focus.y += 10 * window(t, 25, 28.4f, 34, 37.5f);
  lens.focus.y *= 1 - ease(37, 43.4, t);
  lens.focus += V{cosf(lens.angle), 0, sinf(lens.angle)} * (-167 * tail);
  if (cover) {
    lens.angle = 0;
    lens.roll = 0;
    lens.focus = {-122, 0, 0};
    lens.d = 766;
    lens.tilt = pi * .5;
    night = city = flower = 0;
  }
  lens.place();
}
// Opaque geometry and additive filaments use one reciprocal-depth buffer.
float *depth;
void allocate(int w) {
  init(w);
  depth = (float *)calloc(W * H, sizeof(float));
}
void scan(V a, V b, V c, V color) {
  a = a * px;
  b = b * px;
  c = c * px;
  float det = (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
  if (fabsf(det) < .008f)
    return;
  float k = 1.f / det;
  float dx = ((b.z - a.z) * (c.y - a.y) - (c.z - a.z) * (b.y - a.y)) * k;
  float dy = ((c.z - a.z) * (b.x - a.x) - (b.z - a.z) * (c.x - a.x)) * k;
  if (a.y > b.y) {
    V tmp = a;
    a = b;
    b = tmp;
  }
  if (a.y > c.y) {
    V tmp = a;
    a = c;
    c = tmp;
  }
  if (b.y > c.y) {
    V tmp = b;
    b = c;
    c = tmp;
  }
  if (c.y < 0 || a.y >= H)
    return;
  float slope = (c.x - a.x) / (c.y - a.y);
  for (int half = 0; half < 2; half++) {
    V q = half ? b : a, r = half ? c : b;
    if (r.y <= q.y)
      continue;
    float sl = (r.x - q.x) / (r.y - q.y);
    int lo = fmaxf(ceilf(q.y), 0), hi = fminf(ceilf(r.y), H);
    for (int j = lo; j < hi; j++) {
      float x = a.x + (j - a.y) * slope, y = q.x + (j - q.y) * sl;
      int left = fmaxf(0, ceilf(fminf(x, y))),
          right = fminf(W, ceilf(fmaxf(x, y)));
      float z = a.z + (j - a.y) * dy + (left - a.x) * dx;
      for (int n = j * W + left; n < j * W + right; n++, z += dx)
        if (z > depth[n]) {
          depth[n] = z;
          light[0].m[n] = color;
        }
    }
  }
}
V projectDepth(V q) {
  V p = lens.project(q);
  p.z = 1 / q.z;
  return p;
}
void face(V a, V b, V c, V d, V color) {
  V input[] = {lens.view(a), lens.view(b), lens.view(c), lens.view(d)}, out[6];
  int count = 0;
  V prev = input[3];
  for (V q : input) {
    if ((prev.z > .65f) != (q.z > .65f))
      out[count++] =
          projectDepth(mix(prev, q, (.65f - prev.z) / (q.z - prev.z)));
    if (q.z > .65f)
      out[count++] = projectDepth(q);
    prev = q;
  }
  for (int i = 2; i < count; i++)
    scan(out[0], out[i - 1], out[i], color);
}
V fog(V c, float dist) {
  float a = 1 / (1 + sq(fmaxf(0, dist - 24) * .0065f) * city);
  return mix(V{.011, .02, .068}, c, a);
}
void wire(V a, V b, V col, float gain = 1) {
  V v = lens.view(a), w = lens.view(b);
  if (v.z < .8f && w.z < .8f)
    return;
  if (v.z < .8f)
    v = mix(v, w, (.8f - v.z) / (w.z - v.z));
  if (w.z < .8f)
    w = mix(w, v, (.8f - w.z) / (v.z - w.z));
  v = projectDepth(v) * px;
  w = projectDepth(w) * px;
  if (fminf(v.x, w.x) > W || fmaxf(v.x, w.x) < 0 || fminf(v.y, w.y) > H ||
      fmaxf(v.y, w.y) < 0)
    return;
  V r = w - v;
  float length = sqrtf(sq(r.x) + sq(r.y));
  int count = 1 + int(length);
  col = col * (px * gain * length / count);
  r = r * (1.f / count);
  for (int i = 0; i < count; i++, v += r) {
    if (v.x < 0 || v.y < 0 || v.x >= W - 1 || v.y >= H - 1)
      continue;
    int n = int(v.y) * W + int(v.x);
    if (depth[n] < v.z * 1.012f)
      dot(v.x, v.y, col);
  }
}
void lightAt(V p, float radius, V color, float bokeh = 0, float limit = 75) {
  V q = lens.screen(p);
  if (q.z < .8f || q.x < 0 || q.y < 0 || q.x >= 1919 || q.y >= 1079)
    return;
  if (q.z * depth[int(q.y * px) * W + int(q.x * px)] > 1.024f * px)
    return;
  float s = radius * lens.f / q.z;
  spark(q, fminf(limit, s), color, bokeh);
}
void panel(V p, V a, V b, V c) {
  face(p - a - b, p + a - b, p + a + b, p - a + b, c);
}
void box(V p, V a, V b, V h, V base, V cap) {
  float side = dp(lens.pos - p, a) > 0 ? 1 : -1,
        front = dp(lens.pos - p, b) > 0 ? 1 : -1;
  panel(p + a * side, b, h, base * .61f);
  panel(p + b * front, a, h, base);
  panel(p + h, a, b, cap);
  if (p.y > lens.pos.y + h.y)
    panel(p - h, a, b, base * .46f);
}
