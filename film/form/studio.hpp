// Small deterministic 3D rasterizer for the kinetic sculptures. Camera faces
// -Z. One unit is 1/10 of frame height at the centre of the stage.
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

constexpr float pi = 3.14159265359f, tau = 2 * pi;
float clamp(float x, float lo = 0, float hi = 1) {
  return x < lo ? lo : x > hi ? hi : x;
}
float square(float x) { return x * x; }
float ease(float x) {
  x = clamp(x);
  return x * x * (3 - 2 * x);
}
float ramp(float t, float a, float b) { return ease((t - a) / (b - a)); }
float mix(float a, float b, float u) { return a + (b - a) * u; }
float hash(int n) {
  uint32_t x = (uint32_t)n * 747796405u + 2891336453u;
  x = ((x >> ((x >> 28u) + 4u)) ^ x) * 277803737u;
  return ((x >> 22u) ^ x) * 2.32830644e-10f;
}
struct V {
  float x, y, z;
  V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
  V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
  V operator*(float f) const { return {x * f, y * f, z * f}; }
  V operator*(V b) const { return {x * b.x, y * b.y, z * b.z}; }
};
float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V unit(V a) { return a * (1 / sqrtf(dot(a, a) + 1e-14f)); }
V mix(V a, V b, float f) { return a + (b - a) * f; }
V radial(float r, float a, float z = 0) {
  return {r * cosf(a), r * sinf(a), z};
}
struct Frame {
  V origin = {0, 0, 0}, x = {1, 0, 0}, y = {0, 1, 0}, z = {0, 0, 1};
  V dir(V p) const { return x * p.x + y * p.y + z * p.z; }
  V at(V p) const { return origin + dir(p); }
  Frame move(float a, float b, float c) const {
    return {at({a, b, c}), x, y, z};
  }
  Frame shift(V p) const { return {at(p), x, y, z}; }
  Frame rx(float a) const {
    float c = cosf(a), s = sinf(a);
    return {origin, x, y * c + z * s, z * c - y * s};
  }
  Frame ry(float a) const {
    float c = cosf(a), s = sinf(a);
    return {origin, x * c - z * s, y, z * c + x * s};
  }
  Frame rz(float a) const {
    float c = cosf(a), s = sinf(a);
    return {origin, x * c + y * s, y * c - x * s, z};
  }
};
const V blue = {.116f, .219f, .964f}, night = {.043f, .051f, .112f},
        white = {.98f, .975f, .936f}, lilac = {.698f, .654f, 1},
        chartreuse = {.83f, .98f, .134f}, orange = {1, .315f, .125f},
        silver = {.66f, .706f, .768f}, paper = {.953f, .959f, .968f};
int W, H;
float eye, focal, flat;
V clearColor;
struct Sample {
  float depth;
  V n, color;
};
Sample *pixels;
unsigned char *image;
struct Point {
  V p, n;
};
struct Projected {
  float x, y, inv;
  V n;
};
Point vertex(const Frame &f, V p, V n) { return {f.at(p), f.dir(n)}; }
Projected project(Point v) {
  float d = 1 / (eye - v.p.z);
  return {W * .5f + v.p.x * d * focal, H * .5f - v.p.y * d * focal, d, v.n * d};
}
void tri(Projected a, Projected b, Projected c, V color) {
  float dx = b.x - a.x, dy = b.y - a.y, ex = c.x - a.x, ey = c.y - a.y;
  float det = dx * ey - dy * ex;
  if (fabsf(det) < .0001f)
    return;
  int x0 = (int)ceilf(fmaxf(0, fminf(a.x, fminf(b.x, c.x))));
  int x1 = (int)floorf(fminf(W - 1, fmaxf(a.x, fmaxf(b.x, c.x))));
  int y0 = (int)ceilf(fmaxf(0, fminf(a.y, fminf(b.y, c.y))));
  int y1 = (int)floorf(fminf(H - 1, fmaxf(a.y, fmaxf(b.y, c.y))));
  if (x0 > x1 || y0 > y1)
    return;
  float ux = ey / det, uy = -ex / det, vx = -dy / det, vy = dx / det;
  for (int j = y0; j <= y1; j++) {
    float u = ux * (x0 - a.x) + uy * (j - a.y),
          v = vx * (x0 - a.x) + vy * (j - a.y);
    Sample *pixel = pixels + j * W + x0;
    for (int i = x0; i <= x1; i++, u += ux, v += vx, pixel++) {
      if (u < -.00003f || v < -.00003f || u + v > 1.00003f)
        continue;
      float w = 1 - u - v, depth = a.inv * w + b.inv * u + c.inv * v;
      if (depth <= pixel->depth)
        continue;
      *pixel = {depth, a.n * w + b.n * u + c.n * v, color};
    }
  }
}
void face(Point a, Point b, Point c, Point d, V color) {
  const float nearZ = eye - .28f;
  if (a.p.z < nearZ && b.p.z < nearZ && c.p.z < nearZ && d.p.z < nearZ) {
    auto A = project(a), B = project(b), C = project(c), D = project(d);
    tri(A, B, C, color);
    tri(A, C, D, color);
    return;
  }
  Point polygon[] = {a, b, c, d, a};
  Projected clipped[8];
  int count = 0;
  for (int i = 0; i < 4; i++) {
    Point p = polygon[i], q = polygon[i + 1];
    if (p.p.z < nearZ)
      clipped[count++] = project(p);
    if ((p.p.z < nearZ) != (q.p.z < nearZ)) {
      float t = (nearZ - p.p.z) / (q.p.z - p.p.z);
      clipped[count++] = project({mix(p.p, q.p, t), mix(p.n, q.n, t)});
    }
  }
  for (int i = 2; i < count; i++)
    tri(clipped[0], clipped[i - 1], clipped[i], color);
}
void sphere(Frame f, float radius, V color, int segments = 32) {
  if (f.origin.z - radius > eye)
    return;
  Point prev[129], row[129];
  for (int j = 0; j <= segments / 2; j++) {
    float t = pi * j / (segments / 2) - pi * .5f;
    for (int i = 0; i <= segments; i++) {
      V n = radial(cosf(t), tau * i / segments, sinf(t));
      row[i] = vertex(f, n * radius, n);
      if (i && j)
        face(prev[i - 1], prev[i], row[i], row[i - 1], color);
    }
    memcpy(prev, row, (segments + 1) * sizeof(Point));
  }
}
// Lathe a filleted rectangular cross section. A partial sweep gives an arch.
void ring(Frame f, float radius, float width, float depth, V color,
          float arc = tau, int segments = 96, float bevel = .045f,
          int stripes = 0, V alternate = white) {
  float h = width * .5f, d = depth * .5f, b = fminf(bevel, fminf(h, d) * .999f);
  struct Slice {
    float r, z, nr, nz;
  } section[20];
  int count = 0;
  for (int k = 0; k < 4; k++) {
    float x = (k == 0 || k == 3 ? 1 : -1) * (h - b),
          z = (k < 2 ? 1 : -1) * (d - b);
    for (int j = 0; j < 4; j++) {
      float a = (k + j / 3.f) * pi / 2;
      section[count++] = {radius + x + cosf(a) * b, z + sinf(a) * b, cosf(a),
                          sinf(a)};
    }
  }
  Point prev[20], row[20];
  for (int i = 0; i <= segments; i++) {
    float t = arc * i / segments;
    V dir = f.dir(radial(1, t));
    V paint = stripes && i > 0 && ((i - 1) * stripes / segments) % 2 ? alternate
                                                                     : color;
    for (int j = 0; j < count; j++) {
      auto s = section[j];
      row[j] = {f.origin + dir * s.r + f.z * s.z, dir * s.nr + f.z * s.nz};
    }
    for (int j = 0; j < count; j++) {
      int k = (j + 1) % count;
      if (i)
        face(prev[j], prev[k], row[k], row[j], paint);
      if (arc < tau - .0001f && (i == 0 || i == segments)) {
        V n = f.dir(radial(i ? 1 : -1, t + pi * .5f));
        Point center = {f.origin + dir * radius, n};
        face(center, {row[j].p, n}, {row[k].p, n}, center, paint);
      }
    }
    memcpy(prev, row, count * sizeof(Point));
  }
}
void disk(Frame f, float radius, float depth, V color, int segments = 60,
          float bevel = .027f) {
  ring(f, radius * .5f, radius, depth, color, tau, segments, bevel);
}
void box(Frame f, float w, float h, float depth, V color, float bevel = .032f) {
  // Fill the faces of a cube, rounding just the border of each plane.
  V half = {w * .5f, h * .5f, depth * .5f};
  float b = fminf(bevel, fminf(half.x, fminf(half.y, half.z)) * .96f);
  for (int axis = 0; axis < 3; axis++) {
    V size = axis == 0   ? half
             : axis == 1 ? V{half.y, half.z, half.x}
                         : V{half.z, half.x, half.y};
    Frame g = axis == 0   ? f
              : axis == 1 ? Frame{f.origin, f.y, f.z, f.x}
                          : Frame{f.origin, f.z, f.x, f.y};
    float a = size.x - b, c = size.y - b, z = size.z - b;
    float u[] = {-size.x, -a, a, size.x}, v[] = {-size.y, -c, c, size.y};
    for (int side = -1; side <= 1; side += 2) {
      Point grid[4][4];
      for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++) {
          V center = {i > 1 ? a : -a, j > 1 ? c : -c, side * z};
          V n = unit(V{u[i], v[j], side * size.z} - center);
          grid[j][i] = vertex(g, center + n * b, n);
          if (i && j)
            face(grid[j - 1][i - 1], grid[j - 1][i], grid[j][i], grid[j][i - 1],
                 color);
        }
    }
  }
}
float shine(float f) {
  f = square(f);
  f = square(f);
  f = square(f);
  return square(f);
}
unsigned char channel(float x) { return (unsigned char)(clamp(x) * 255 + .5f); }
void lighting() {
  const V key = unit({-.42f, .76f, .58f});
  const V bounce = unit({.92f, -.05f, .39f});
  float effect = 1 - flat;
  int taps[12];
  for (int k = 0; k < 12; k++) {
    float a = k * 2.4f, r = (2 + .48f * k * k) * H / 900;
    taps[k] = int(sinf(a) * r) * W + int(cosf(a) * r);
  }
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int offset = j * W + i;
      Sample p = pixels[offset];
      V out = clearColor;
      float slope = 1.f - i / float(W) * .068f - j / float(H) * .049f;
      if (p.depth > 0) {
        float z = 1 / p.depth;
        V n = unit(p.n), view = unit({W * .5f - i, j - H * .5f, focal});
        if (dot(n, view) < 0)
          n = n * (-1);
        float ao = 0, shadow = 0;
        for (int k = 0; k < 12; k++) {
          int o = offset + taps[k];
          if (o >= 0 && o < W * H && abs(o % W - i) < 128) {
            float delta = (pixels[o].depth - p.depth) * z;
            ao += clamp(delta * 90 - .04f * k) * clamp(1 - delta * 2);
          }
          int x = i - 1 - k * k * H / 2400, y = j - 2 - 2 * k * k * H / 2400;
          if (x >= 0 && y >= 0) {
            float delta = (pixels[y * W + x].depth - p.depth) * z;
            shadow += clamp((delta - (j - y) / focal * .93f) * 90) *
                      clamp(1 - delta * 1.8f);
          }
        }
        float keyValue = clamp(dot(n, key) * .68f + .32f);
        float occ = clamp(1 - ao * .05f - shadow * .032f, .46f, 1);
        V reflected = n * (2 * dot(n, view)) - view;
        float specular = shine(clamp(dot(reflected, key)));
        float edge = square(square(1 - clamp(dot(n, view))));
        float sheen = .34f * specular +
                      .17f * shine(clamp(dot(reflected, bounce))) + .2f * edge;
        float panel = square(clamp((reflected.y - .60f) * 6)) *
                      clamp(1.6f - fabsf(reflected.x) * 2.4f);
        V paint = p.color;
        V light = {.53f + .58f * keyValue, .54f + .56f * keyValue,
                   .64f + .48f * keyValue};
        V lit = (paint * light + V{.091f, .105f, .149f} * (1 - keyValue)) *
                (occ * slope);
        lit = lit + V{1, 1, 1} * ((sheen + .14f * panel) * occ);
        if (paint.x == silver.x && paint.y == silver.y) {
          float value = .15f + .76f * ramp(reflected.y, -.27f, .65f) -
                        .42f * ramp(reflected.y, .62f, .67f);
          value += .42f * shine(1 - fabsf(reflected.y + .36f)) + .32f * panel;
          lit = mix(V{.031f, .053f, .15f}, paper, clamp(value + sheen)) * occ;
        }
        out = mix(paint, lit, effect);
      } else
        out = clearColor * mix(1, slope + .044f, effect);
      float grain = (hash(offset) * 2 - 1) * .012f * effect;
      image[3 * offset] = channel(out.x + grain);
      image[3 * offset + 1] = channel(out.y + grain);
      image[3 * offset + 2] = channel(out.z + grain);
    }
}
