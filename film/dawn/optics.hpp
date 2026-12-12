#pragma once
#include "stage.hpp"
constexpr float radius = 3390;
V glassTint[8192];
void spectrum() {
  for (int i = 0; i < 8192; i++) {
    float p = i * tau / 8192;
    glassTint[i] = {.50f + .49f * cosf(p), .51f + .39f * cosf(p - 2.41f),
                    .59f + .41f * cosf(p - 4.13f)};
  }
}
V tint(float v) { return glassTint[int(v * 8192) & 8191]; }
float mod1(float v) { return fabsf(fract(v) - .5f); }
float fres(float x, float s) { return 1 / (1 + sq(x / s)); }
V silicon(float x, float z, float r) {
  float u = x / 924, v = z / 518;
  float a = mod1(u + .5f), b = mod1(v + .5f), edge = fminf(.5f - a, .5f - b);
  float w = hash(int(floorf(2 * u + 1)), int(floorf(2 * v + 1)));
  float seg = hash(int(floorf(24 * u)), int(floorf(15 * v)));
  float sub = mod1(x * .026f) * mod1(z * .033f);
  float pat = .137f + .3f * seg + .48f * sub + .28f * w;
  if (mod1(u * 8) > .47f || mod1(v * 7) > .47f)
    pat *= 1.4f;
  V spectral =
      tint(.46f + u * .107f - v * .085f + .35f * glint + .42f * r / radius);
  V col = mix(V{.018, .068, .236}, spectral * .36f,
              .05f + .18f * sat(.35f + v * .085f)) *
          pat;
  col += V{.16, .47, .88} * (.21f * pat * pat);
  if (edge < .013)
    col = opal * (.74f + hash(int(u * 50), int(v * 25)) * .65f);
  else if (edge < .024)
    col = indigo * .06f;
  float wave = x * .00023f + z * .00036f + .23f * glint;
  col += tint(wave * 1.48f - .25f) *
         (.43f * fres(wave - .5f, .125f) + .22f * fres(wave + .74f, .085f));
  if (fabsf(u) < .5 && fabsf(v) < .5) {
    float rim = ease(.12, 0, edge);
    float bus = fminf(mod1(x * .167f), mod1(z * .154f));
    V lines =
        mix(ice, gold, seg) * (.025f + (.08f + rim * .5f) * fres(bus, .055f));
    col = mix(col, V{.003, .012, .042} + lines, die * .94f);
    if (edge < .008)
      col += gold * (die * 1.35f);
    if (imprint > 0) {
      V m = emblem(x, z);
      float stamp = 1 - ease(.80f, .96f, m.x);
      V base = mix(V{1.21, 1.28, 1.38} + lines, col, .17f + rim * .8f);
      col = mix(col, mix(base, m * m * 1.14f, stamp),
                imprint * ease(.001, .04, edge));
    }
  }
  return col;
}
// Intersect a stack of optical flats above the patterned wafer. The rims,
// beveled edges, internal coating and refracted caustic are evaluated along
// the same view rays used to rasterize the architecture.
void bench() {
  float r0 = radius, spin = label ? tau * t / 8 : t * .47f;
  float expand = label ? 1 : 1 - ease(.35, 3.85, t) + .58f * ease(52.2, 56, t);
  float angle = label ? .73f * cosf(spin) : .82f * cosf(.8f * t);
  float h[3] = {95 + 390 * expand, 170 + 1060 * expand, 240 + 1860 * expand};
  float az[3] = {.351f + .97f * angle, 1.75f - .62f * angle,
                 2.24f + .3f * angle};
  for (int j = 0; j < H; j++) {
    float sy = (j / px - 540) / lens.f;
    V base = lens.fwd + lens.down * sy;
    for (int i = 0; i < W; i++) {
      float sx = (i / px - 960) / lens.f;
      V ray = base + lens.side * sx;
      float k = lens.pos.y / fmaxf(.0001f, -ray.y);
      V p = lens.pos + ray * k;
      float x = p.x, z = p.z;
      float rr = sqrtf(sq(x) + sq(z));
      float shade = fres((sqrtf(sq(x - 168) + sq(z - 355)) - 2990), 720);
      float caustic = sq(fres(rr / r0 - 1.072f, .049f));
      float ramp = sat(.46f + .45f * sx + .63f * sy);
      V paper = mix(V{.88, 1.14, 1.57}, V{1.81, 1.44, 1.16}, ramp);
      V c =
          paper * (1 - .68f * shade) +
          tint(.5f + rr / r0 * 2 + sx * .9f + angle * .19f) * (.67f * caustic);
      if (rr < r0) {
        c = silicon(x, z, rr);
        if (rr > r0 - 72)
          c = mix(royal, opal,
                  .19f + .6f * sq(cosf(.14f * (r0 - rr))) + .3f * x / r0);
      }
      if ((lens.pos.y > 380 && (t <= 6.4f || label)) || (!label && t >= 51)) {
        for (int n = 0; n < 3; n++) {
          if (lens.pos.y < h[n])
            continue;
          V q = p - ray * (h[n] / (-ray.y));
          float r = sqrtf(q.x * q.x + q.z * q.z),
                R = radius * (1.045f - .089f * n), d = R - r;
          float alpha = label ? 1 : 1 - ease(3.7, 6.2, t) + ease(51.2, 54.3, t);
          if (alpha <= 0)
            continue;
          float thick = 55 + 85 * expand;
          V foot = q + ray * (thick / (-ray.y));
          if (d < 0 && sq(foot.x) + sq(foot.z) < R * R) {
            float theta = atan2f(q.x, q.z);
            float side = .135f +
                         .89f * sq(cosf(theta * 2 + 1.74f * n - angle)) +
                         .38f * sq(cosf(theta * 9));
            float band =
                sat((r - R) / (hypotf(foot.x - q.x, foot.z - q.z) + .01f));
            V polish = mix(V{.008, .041, .135}, n == 1 ? peach : ice,
                           side * (.26f + .41f * sq(sinf(167 * theta))));
            c = mix(c,
                    polish * (.56f + .65f * sq(sinf(band * 13))) +
                        opal * (fres(band - .13f, .036f) * side),
                    alpha * .86f);
          }
          if (d < -8)
            continue;
          float u = q.x / R, v = q.z / R, rho = r / R, phi = az[n],
                m = u * cosf(phi) + v * sinf(phi);
          float shine =
              .023f * fres(m - .54f, .19f) + .31f * fres(m - .76f, .024f);
          float diff = fres(rho - .95f, .068f);
          V hue = tint(.35f * m + .24f * n + .66f * rho);
          V plate = c * (.778f + .057f * m) +
                    hue * (.065f * diff + shine * .55f) +
                    opal * (.018f + .43f * shine);
          if (d < 92) {
            float edge = .13f + .76f * sq(m) + 1.63f * sq(sq(m));
            V metal = mix(V{.045, .092, .205}, n == 1 ? cream : opal,
                          sat(.45f + .49f * m));
            float bevel = fres(d - 12, 4) + .68f * fres(d - 37, 7) +
                          .19f * fres(d - 73, 3);
            plate = metal * ((.13f + .57f * sq(sinf(.049f * d))) * edge) +
                    opal * (bevel * edge * .53f) + hue * (.68f * bevel);
            if (d < 2)
              plate = V{.003, .023, .12};
          } else if (d < 226) {
            float arc = atan2f(u, v) * (.5f / pi);
            float rat = mod1(arc * 180 + angle * n * 4);
            if (rat > .43 && d < 119 + 55 * mod1(arc * 30) * 3)
              plate += opal * .86f;
            plate += hue * (.32f * fres(d - 218, 4));
          }
          plate += opal * (.17f * diff * fres(m - .6f, .17f));
          c = mix(c, plate, alpha);
        }
      }
      light[0].m[j * W + i] = c;
      depth[j * W + i] = 0;
    }
  }
  if (label || t < 3.7f || t > 53.4f) {
    float k = label ? 1 : 1 - ease(.2, 3.2, t) + .34f * ease(53.5, 56, t);
    V prev[3] = {};
    for (int i = 0; i <= 200; i++) {
      float u = i * .005f;
      V root = bez({-1820, h[2], 1040}, {-960, h[2], -670}, {660, h[2], 850},
                   {1700, h[2], -1280}, u);
      float span = powf(fmaxf(0, sinf(pi * u)), .84f) * (1.13f - u * .38f),
            b = .57f * sinf(5 * u + angle);
      V normal = unit(V{.56f - b, 0, 1}), tangent = rightOf(normal) * -1;
      V ink = mix(cream, coral, u) *
              (.4f + 1.45f * fres(u - .5f * angle - .48f, .12f));
      if (i)
        wire(prev[0], root, white, 2.5f * k);
      prev[0] = root;
      for (int s = -1; s <= 1; s += 2) {
        V to =
            root + (normal * (s * (s > 0 ? 520 : 680)) + tangent * 840) * span;
        if (i)
          wire(prev[s + 1 + (s < 0)], to, ink, 1.24f * k);
        prev[s + 1 + (s < 0)] = to;
        if (i % 2 == 0) {
          V last = root;
          for (int j = 1; j <= 10; j++) {
            V q = bez(root,
                      root + normal * (s * span * 186) + tangent * (260 * span),
                      to - tangent * (420 * span), to, j * .1f);
            wire(last, q, ink, k * (1.02f + .44f * (i % 10 == 0)));
            last = q;
          }
        }
      }
    }
  }
  if (t < 6.1f || label) {
    float k = label ? 1 : 1 - ease(3.1, 5.9, t);
    for (int i = 0; i < 3; i++) {
      float a = (i == 0 ? 2.4f : i == 1 ? .31f : 4.f) + angle * .56f;
      V q = lens.screen(polar(a) * (radius * (1.04f - .089f * i)) + up * h[i]);
      if (q.z > 0 && q.x > 0 && q.y > 0 && q.x < 1920 && q.y < 1080) {
        spark(q, 131, peach * (.93f * k));
        star(q, 89, white * (6 * k), a * .32f);
      }
    }
  }
}
V sunAxis;
void firmament() {
  float s = dawn;
  sunAxis = unit({1.22f - .05f * s, -.082f + .186f * s, -1});
  for (int j = 0; j < mist.h; j++)
    for (int i = 0; i < mist.w; i++) {
      V q = unit(lens.fwd + lens.side * ((i * 8 / px - 960) / lens.f) +
                 lens.down * ((j * 8 / px - 540) / lens.f));
      float alt = fabsf(q.y), lightness = sat(.48f + .56f * dp(q, sunAxis));
      float horizon = fres(alt, .142f);
      float sun = sq(1 - dp(q, sunAxis));
      V low = mix(V{.037, .013, .082},
                  V{.49, .116, .076} * (.30f + .75f * lightness), s);
      V high = mix(V{.004, .009, .038}, V{.017, .053, .156}, s);
      float n = 0, xx = q.x * 6 + q.z * 2.2f + .013f * t,
            yy = q.y * 26 + q.z * 3.8f;
      for (int k = 0; k < 5; k++) {
        n += noise(xx, yy) * (.6f / (1 << k));
        float d = xx * 1.92f + .66f * yy;
        yy = 1.92f * yy - .66f * xx;
        xx = d;
      }
      V c = mix(high, low, horizon) +
            mix(iris, peach, s) * (.007f + n * n * .061f) * horizon;
      c += mix(plum, cream, s) * s *
           ((.015f + .31f * n) * fres(sun, .00043f) +
            .34f * fres(sun, .000015f));
      c +=
          mix(V{.002, .012, .029}, peach * .68f, s) * (.91f * fres(alt, .038f));
      float cloud = ease(.56, .9, n) * (.65f + .35f * cosf(q.z * 8 + .43f));
      c = mix(c,
              c * .41f +
                  mix(iris, peach, s) * (.043f + .47f * s * sq(lightness)),
              cloud);
      c += mix(violet, coral, s) *
           (.17f * fres(n - .83f, .073f) * fres(alt, .32f));
      mist.m[j * mist.w + i] = c;
    }
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int n = j * W + i;
      V a = mist.sample(i * .125f, j * .125f);
      light[0].m[n] = mix(light[0].m[n], a, night * (1 - .92f * imprint));
      depth[n] = 0;
    }
  V u = lens.view(lens.pos + sunAxis);
  if (u.z > .37f && s > 0) {
    V p = lens.project(u);
    float e = s * night;
    spark(p, 410, peach * (.115f * e));
    spark(p, 160, cream * (.73f * e));
    spark(p, 69, white * (3.22f * e), 1);
    for (int i = 0; i < 96; i++) {
      float x = (i - 48) * .11f;
      line(p + X * (x * 135), p + X * ((x + .11f) * 135),
           peach * (e * fres(x, .98f)));
    }
  }
  RNG g{53219};
  for (int n = 0; n < 4900; n++) {
    V d = unit(V{g.n(), g() * .93f, g.n()});
    float r = g();
    V a = lens.view(lens.pos + d);
    if (a.z < .2f)
      continue;
    V p = lens.project(a);
    if (p.x < 0 || p.y < 0 || p.x >= 1920 || p.y >= 1080)
      continue;
    spark(p, .55f + r * r * 2.2f,
          opal * (night * (1 - s) * (.04f + .53f * sq(sinf(n + t)))));
  }
}
void develop() {
  for (int i = 1; i <= 7; i++)
    light[i].down(light[i - 1]);
  for (int i = 6; i >= 1; i--)
    light[i].blend(light[i + 1], .83f);
  static unsigned char curve[65536];
  if (!curve[2048])
    for (int i = 0; i < 65536; i++) {
      float v = i / 4096.f,
            a = v < .55f ? v : .55f + .45f * (1 - expf(-2.71f * (v - .55f)));
      curve[i] = 255.98f * sqrtf(a);
    }
  RNG g{6655};
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int id = j * W + i;
      V c = light[0].m[id] + light[1].sample(.5f * i, .5f * j) *
                                 (.013f + .262f * night * (1 - imprint));
      c = c *
          (1 - .21f * night * (sq((i * 2.f - W) / W) + sq((j * 2.f - H) / H)));
      float n = (g() - .5f) * (36 - 25 * night);
      auto byte = [&](float v) {
        return curve[int(fminf(65535, fmaxf(v * 4096 + n, 0)))];
      };
      rgb[id * 3] = byte(c.x);
      rgb[id * 3 + 1] = byte(c.y);
      rgb[id * 3 + 2] = byte(c.z);
    }
  if (!label)
    credit::draw(rgb, W, t - 52.75f, true, true);
  fwrite(rgb, 3, W * H, stdout);
}
