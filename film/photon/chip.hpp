#pragma once
#include "mask.hpp"
// Orthographic macro camera. x/y lie on the die, z is its normal.
struct Lens {
  float x, y, size, c, s, a, b;
  Lens(float x, float y, float size, float angle, float elevation)
      : x(x), y(y), size(size), c(cosf(angle)), s(sinf(angle)),
        a(sinf(elevation)), b(cosf(elevation)) {}
  V world(float dx, float dy, float z = 0) const {
    float u = (dx - x) / size, v = ((dy - y) / size + b * z) / a;
    return {u * c + v * s, v * c - u * s, z};
  }
  V screen(float u, float v, float z) const {
    return {x + size * (u * c - v * s),
            y + size * (a * (u * s + v * c) - z * b), z};
  }
};
float box(float x, float y, float r) { return fmaxf(fabsf(x), fabsf(y)) - r; }
float rect(float x, float y, float w, float h) {
  return fmaxf(fabsf(x) - w, fabsf(y) - h);
}
float segment(float x, float y, float ax, float ay, float bx, float by) {
  x -= ax;
  y -= ay;
  float u = bx - ax, v = by - ay, f = sat((x * u + y * v) / (u * u + v * v));
  return sqrtf(sq(x - u * f) + sq(y - v * f));
}
// The S is two circular strokes with a common tangent. Dimensions in ems.
float symbol(float x, float y) {
  x += .064f;
  y -= .007f;
  float u = x + .01f, v = y + .071f;
  float d = sqrtf(sq(u) + sq(v)) - .074f;
  float s = (u <= 0 || v < 0) ? fabsf(d) : 1;
  u = x - .01f;
  v = y - .071f;
  d = sqrtf(sq(u) + sq(v)) - .074f;
  s = fminf(s, (u >= 0 || v > 0) ? fabsf(d) : 1);
  s = fminf(s, segment(x, y, -.01f, .003f, .01f, -.003f));
  s = fminf(s, rect(x - .154f, y - .047f, .022f, .102f) + .021f);
  return fminf(s - .021f, sqrtf(sq(x - .154f) + sq(y + .117f)) - .026f);
}
float crest(float x, float y) {
  float u = fabsf(x);
  float d = segment(u, y, 0, .022f, 0, .142f) - .015f;
  d = fminf(d, segment(u, y, 0, .08f, .046f, .145f) - .009f);
  for (int i = 0; i < 4; i++) {
    float x0 = .026f + .013f * i, y0 = .04f + .034f * i;
    float ax = .071f + .022f * i, ay = -.035f + .048f * i;
    float bx = .215f - .013f * i, by = -.18f + .068f * i;
    d = fminf(d, segment(u, y, x0, y0, ax, ay) - .012f);
    d = fminf(d, segment(u, y, ax, ay, bx, by) - .012f);
  }
  d = fminf(d, segment(u, y, 0, -.053f, 0, .042f) - .016f);
  d = fminf(d, segment(x, y, -.004f, -.056f, .038f, -.063f) - .011f);
  d = fminf(d, sqrtf(sq(x) + sq(y + .147f)) - .028f);
  return d;
}
float glint(float x) { return 1 / (1 + sq(x)); }
V strip(float t, float p) {
  float g = glint((p - .39f - .21f * sinf(t * 2.f)) * 15);
  float l = glint((p + .54f + .31f * sinf(t)) * 7);
  return V{.82, .96, 1} * (.76f * g + .4f * l) +
         V{1, .72, .4} * (.42f * glint((p + .18f + .36f * sinf(t)) * 30));
}
void base(const Lens &cam, float t, float hover) {
  for (int j = 0; j < H; j++) {
    V pos = cam.world(0, j / px, -.21f),
      step = V{cam.c, -cam.s, 0} * (1 / (cam.size * px));
    for (int i = 0; i < W; i++, pos += step) {
      float x = pos.x, y = pos.y;
      float a = fabsf(x), b = fabsf(y), u = fmaxf(a, b), v = fminf(a, b);
      float shadow = fmaxf(0, box(x - .16f, y - .23f, 1.02f));
      float ao = glint(shadow * (4 - hover));
      V c = V{.976, .979, .974} - V{.039, .026, .016} * (i / float(W));
      float strength = ease(390, 1240, i / px);
      if (v < 1.42f && u < 3.4f) {
        float lane = v * 18 + .14f;
        float f = fract(lane);
        float end = 1.24f + hash(int(lane), 4) * 1.35f;
        float r = fabsf(f - .5f);
        if (u > 1.05f && r < .17f && u < end) {
          c = mix(c, f < .055f + .37f ? V{.58, .66, .69} : V{1, 1, 1},
                  strength * .48f);
        }
        if (sq(f - .5f) + sq((u - end) * 18) < .095f)
          c = mix(c, nickel, strength * .8f);
        if (int(lane) % 7 == 3 && r < .057f && u < end)
          c = mix(c, brass, strength * .56f);
      }
      float fade = glint(1.6f * (u - 1)) * glint(.85f * v);
      c = c - V{.18, .13, .085} * (ao * .87f + fade * .12f);
      c += V{1, .26, .028} *
           (glint((u - 1.25f) * 6) * .083f * (1 + sinf(t + .5f)) * strength);
      light[0].m[j * W + i] = c;
    }
  }
}
V iceGlass(float l, float k) {
  return V{.15, .23, .26} *
         (glint((l - .75f) * 8) * .9f + .32f * sinf(k * 39 + l * 16));
}
void slab(const Lens &cam, int kind, float scale, float z, float depth, float t,
          float heat, bool logo) {
  float radius = scale * cam.size * (fabsf(cam.c) + fabsf(cam.s));
  int j0 = fmaxf(0, (cam.y - radius * cam.a - cam.size * z * cam.b - 3) * px);
  int j1 = fminf(
      H, (cam.y + radius * cam.a - cam.size * (z - depth) * cam.b + 3) * px);
  int i0 = fmaxf(0, (cam.x - radius - 3) * px),
      i1 = fminf(W, (cam.x + radius + 3) * px);
  float slope = cam.b / (cam.a * scale);
  int mip = cam.size * px * scale > 799   ? 0
            : cam.size * px * scale > 345 ? 1
                                          : 2;
  float aa = 1 / (cam.size * scale * px);
  for (int j = j0; j < j1; j++) {
    V pos = cam.world(i0 / px, j / px, z) * (1 / scale),
      step = V{cam.c, -cam.s, 0} * aa;
    for (int i = i0; i < i1; i++, pos += step) {
      float x = pos.x, y = pos.y;
      float a = fabsf(x), b = fabsf(y), r = fmaxf(a, b);
      V &out = light[0].m[j * W + i];
      float cut = (a + b - 1.94f) * .707f;
      float d = fmaxf(r - 1, cut);
      if (d > 0) {
        float h = fmaxf((y - 1) / (cam.c * slope), (-x - 1) / (-cam.s * slope));
        h = fmaxf(h, (y - x - 1.94f) / ((cam.c - cam.s) * slope));
        float u = x - h * cam.s * slope, v = y - h * cam.c * slope;
        if (h < 0 || h > depth || box(u, v, 1) > .0001f ||
            fabsf(u) + fabsf(v) > 1.941f)
          continue;
        float l = h / depth;
        float k = fabsf(u) > fabsf(v) ? v : u;
        float q = fract((k + 1) * 34);
        V spec = strip(t, k);
        V c = slate * (a > b ? .77f : 1.06f) + spec * .27f;
        if (kind == 3)
          c = mix(out, V{.15, .37, .43}, .44f) + spec * .62f + iceGlass(l, k);

        else if (l > .21f && l < .84f && q > .25f && q < .85f)
          c = (brass + spec * .32f) * (.57f + .41f * q);
        if (l < .115f || l > .9f)
          c = mix(c, nickel, .63f) + spec * .48f;
        if (l > .38f && l < .46f)
          c += V{.19, .18, .15};
        c = c *
            (.62f + .22f * (a > b) + .41f * glint(10 * (q - .48f)) + .2f * l);
        if (fabsf(v - u) > 1.938f)
          c += V{.15, .19, .22};
        out = c;
        continue;
      }
      float edge = -d;
      V spec = strip(t, x + .3f * y);
      if (kind == 3) {
        float g = glint(5.1f * (x + y * .56f - .8f * sinf(t)));
        float rim = glint(edge * 46);
        V c = mix(out, V{.65, .92, .99}, .057f + g * .2f) + spec * .12f;
        c = mix(c, V{.047, .23, .31}, .54f * glint((edge - .021f) * 37));
        c += V{.29, .58, .67} * (.15f * glint((edge - .027f) * 113));
        c += V{.51, .67, .71} *
             (rim * .66f + .36f * glint((edge - .033f) * 320));
        if (edge > .009f && edge < .026f)
          c = mix(c, slate, .27f);
        if (edge < .005f)
          c = milk;
        out = c;
        continue;
      }
      V c = art[kind].lookup(x, y, mip);
      float refl = .26f + .77f * c.x;
      c = c * (.82f + .21f * sinf(3 * x + y + t)) + spec * (.54f * refl);
      if (kind == 2 && r < .332f) {
        c = coal * .73f + spec * .26f + slate * (.34f + .035f * sinf(1332 * y));
        if (r > .314f)
          c = mix(c, nickel, .67f);
        if (r < .307f) {
          float l = logo ? crest(x, y) : symbol(x, y);
          float alpha = ease(aa, -aa, l);
          c = mix(c + brass * (heat * glint(l * 38) * .91f),
                  foil + spec * .44f + red * heat, alpha);
          if (y < -.229f && y > -.281f && x < -.189f && x > -.275f) {
            float u = (x + .275f) * 24, v = (y + .281f) * 19;
            if ((u < .43f && u > .29f) || (u > 1.65f && u < 1.81f) ||
                (u > 1 && v > .54f && v < .68f) ||
                (u > 1 && u < 1.15f && v < .54f))
              c = foil;
          }
          if (x > .135f && x < .279f && y > .25f && y < .27f &&
              fract(x * 99) < .6f)
            c = nickel;
        }
      }
      if (kind == 2 && r > .33f) {
        float scan =
            glint((r - .29f - .85f * (.5f + .5f * sinf(t * 2 - 1.46f))) * 33);
        c += V{1, .365, .04} * ((.34f + 1.8f * heat) * scan * (.25f + c.x));
        c += teal * (glint((x + y - .76f * sinf(2 * t)) * 16) * .38f);
      }
      if (kind < 2)
        c = c * (.35f + .55f * ease(.78, 1, r));
      if (edge < .007f)
        c = nickel + spec * .33f;
      out = c;
    }
  }
}
void writePaper(float age, float glow) {
  RNG rng{7249};
  auto toByte = [](float x) { return (unsigned char)(sat(x) * 255.99f); };
  for (int i = 0; i < W * H; i++) {
    V c = light[0].m[i];
    float g = (rng() - .5f) * .007f;
    c = mix(c, V{1, 1, .99f}, glow) + V{g, g, g};
    rgb[3 * i] = toByte(c.x);
    rgb[3 * i + 1] = toByte(c.y);
    rgb[3 * i + 2] = toByte(c.z);
  }
  credit::draw(rgb, W, age, true, true);
  fwrite(rgb, 3, W * H, stdout);
  memset(light[0].m, 0, W * H * sizeof(V));
}
void chip(float t, bool title) {
  prepare();
  bool end = t >= 35;
  float q = title ? tau * t / 8 : !end ? .7854f * t : tau * (t - 40) / 8;
  float zoom = end ? 1 - ease(36.f, 38.9f, t) : title ? 0 : ease(.38f, 5, t);
  float angle = -.567f + .081f * sinf(q) - zoom * .246f;
  float tilt = .76f + .043f * sinf(q) + zoom * .54f;
  float elev = .035f * sinf(q);
  float expansion = .34f + .066f * sinf(q) + zoom * .64f;
  float size = 348.f * (1 + 17.f * sq(sq(zoom)));
  float top = .21f + elev + .44f * expansion;
  float focus = cosf(tilt) * top -
                sinf(tilt) *
                    (end ? -.147f * cosf(angle)
                         : (.09f * sinf(angle) - .117f * cosf(angle))) *
                    .96f;
  Lens camera(1344 - 384 * zoom, 567 - 27 * zoom + size * focus * zoom, size,
              angle, tilt);
  base(camera, q, expansion);
  slab(camera, 0, 1.048f, -.18f + elev, .11f, q, 0, false);
  slab(camera, 1, 1, .02f + elev, .09f, q, 0, false);
  slab(camera, 2, .96f, .21f + elev + .44f * expansion, .104f, q, zoom, end);
  slab(camera, 3, .99f, .21f + elev + expansion, .079f, q, zoom, end);
  if (zoom > .76f) {
    V p = camera.screen(.09f * .96f, -.117f * .96f, top);
    if (end)
      p = camera.screen(0, -.147f * .96f, top);
    float intensity = ease(.76f, 1, zoom);
    spark(p, 1360, red * (intensity * .94f));
    spark(p, 630, foil * (intensity * 1.82f));
    star(p, 648, white * intensity);
  }
  writePaper(t - 36.8f, end     ? ease(36.69f, 36, t)
                        : title ? 0
                                : ease(4, 4.8f, t));
}
