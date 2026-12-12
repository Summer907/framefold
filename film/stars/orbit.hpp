#pragma once
// Ray/sphere and ray/plane intersections for a giant planet, its shadow and
// rings.
float ring(float radius) {
  if (radius < 1.21f || radius > 2.72f)
    return 0;
  float n = noise(radius * 108, 2.41f), m = noise(radius * 310, 15.25f);
  float a = ease(1.21, 1.47, radius) * ease(2.52, 2.38, radius);
  a *= 1 - .96f * ease(1.93, 1.947, radius) * ease(2.049, 2.035, radius);
  a *= 1 - .8f * ease(2.275, 2.28, radius) * ease(2.306, 2.3, radius);
  return sat((.17f + .52f * n + .37f * m + .18f * sinf(radius * 56)) * a +
             .36f * bell((radius - 2.58f) * 230) +
             .24f * bell((radius - 2.63f) * 119));
}
void planet(V pos, float r, float roll, float opening, float lightAngle,
            float t, bool moon = false) {
  Rotation turn(-roll);
  V sun = Rotation(lightAngle).z({.96f, 0, 0});
  sun.z = -.28f + .58f * ease(5, 13, t);
  float pale = moon && r > 110 ? ease(14.2f, 16, t) : 0;
  if (pale > 0)
    sun.z = -.82f;
  float daybreak = .014f + .986f * ease(2, 9, t);
  int y0 = fmaxf(0, (pos.y - r * (moon ? 1.18f : 2.8f)) * px),
      y1 = fminf(H, (pos.y + r * (moon ? 1.18f : 2.8f)) * px);
  int x0 = fmaxf(0, (pos.x - r * (moon ? 1.18f : 2.8f)) * px),
      x1 = fminf(W, (pos.x + r * (moon ? 1.18f : 2.8f)) * px);
  float k = sqrtf(1 - opening * opening);
  for (int j = y0; j < y1; j++) {
    V d = turn.z({x0 / px - pos.x, j / px - pos.y, 0}) * (1 / r);
    V dir = turn.z({1 / (r * px), 0, 0});
    for (int i = x0; i < x1; i++, d += dir) {
      float x = d.x, y = d.y, rr = x * x + y * y, a = x * sun.x + y * sun.y;
      V &c = light[0].m[j * W + i];
      if (rr < 1.36f) {
        float dist = sqrtf(rr);
        float air = moon ? .016f : .0105f;
        float w = (dist - 1) / air;
        if (rr < 1) {
          float z = sqrtf(1 - rr);
          float intensity = a + sun.z * z;
          float lat = y * k - opening * z;
          V surface = jove.at(x * .56f + .21f - .042f * t, lat);
          float penumbra = 1;
          if (moon) {
            float reg = clouds(x * 11, y * 11, 5, .66);
            surface =
                mix(V{.032, .059, .12}, V{.36, .32, .27}, sat(.45f + reg));
          } else {
            float s = -lat / (k * sun.y - opening * sun.z);
            if (s > 0)
              penumbra = 1 - .83f * ring(sqrtf(1 + 2 * s * intensity + s * s));
          }
          V night = surface * V{.004, .011, .037};
          V day = surface * V{.89, .76, .63} *
                  (fmaxf(intensity, 0) * 1.34f * penumbra);
          V dusk =
              V{.05, .145, .42} * (.38f * ease(-.38, .41, intensity) * (1 - z));
          c = mix(c, (night + (day + dusk) * daybreak) * (1 - pale),
                  sat((1 - dist) * r * px));
        }
        float bright = .012f + .88f * sq(fmaxf(0, a));
        c += (ice * (1.21f * bell(w * .69f)) +
              azure * (.54f * expf(-fabsf(w) * .16f)) +
              white * (.88f * bell(w * 2))) *
             (bright * (moon ? .31f : .12f + .88f * daybreak) *
              ease(1.36, 1.15, rr));
      }
      if (moon || (rr < 1 && y < 0))
        continue;
      float z = y * k / opening;
      float radius = sqrtf(rr + z * z);
      float density = ring(radius);
      if (density > 0) {
        float b = fminf(0, a + z * sun.z);
        float shade = ease(.89f, 1.02f, rr + z * z - b * b);
        V rocks = mix(V{.29, .48, .82}, V{.94, .73, .53},
                      sat(.2f + .44f * sinf(radius * 12) + .36f * density));
        c = mix(c, rocks * ((.22f + .46f * density) * shade + .010f), density);
      }
    }
  }
}
void sunrise(float t) {
  float p = ease(0, 13.3, t), pull = ease(2.6, 11.3, t),
        eclipse = ease(13.95, 16, t);
  float roll = .26f - .71f * p + .019f * (t - 5);
  float r = 337 + 4400 * sq(1 - pull) - 8 * (t - 11);
  V origin = {923 + 216 * sinf(.45f * t) + 924 * eclipse,
              463 + r - 275 * ease(5, 11, t) - 190 * eclipse, 0};
  float sunrise = .5f + .52f * ease(1, 6, t);
  float shift = .28f - .44f * p;
  float opening = .075f + .274f * ease(5, 13, t);
  background(t, shift, roll * .61f, .97f, .79f);
  V sun = {740 + 32 * t - 1540 * ease(4.1, 9, t),
           origin.y - r + 55 - 28 * t - 155 * ease(3, 6, t), 0};
  if (t > 4)
    planet({1400 + 362 * sinf(.48f * t), -360 + 55 * t, 0}, 49, .14f, .5f, -2.2,
           t, true);
  planet(origin, r, roll, opening, -1.57f - roll - .79f * pull, t);
  if (t > 6.2f) {
    V orb = {(-700 + 236 * (t - 6.2f)), 789 - 59 * (t - 8), 0};
    planet(orb, 93 - 4 * (t - 7), .2f, .6f, -2.31, t, true);
  }
  // Fine ice crosses the lens on a closer orbit.
  RNG rng{123178};
  for (int i = 0; i < 5800; i++) {
    float h = rng.n(), id = rng(), q = rng(), speed = rng(), k = rng();
    V d = Rotation(roll).z({fract(id + (.04f + .14f * speed) * t) * 2800 - 1400,
                            h * 296 + 208 * (t - 8), 0});
    float scale = .41f + q * q * 3 + (k > .986f ? 18 * sq(q) : 0);
    V c = stellar(k) * ((.035f + 1.6f * sq(q)) * ease(5, 7.1, t) *
                        ease(10.5, 9, t) / (1 + .036f * scale * scale));
    spark(d + center, scale, c, .72f);
  }
  float glow = ease(1.48f, 2.94f, t) * ease(8, 4.2, t);
  V tone = mix(V{1, .32, .094}, V{.68, .78, 1}, ease(3.2, 7, t));
  spark(sun, 960, tone * (.18f * glow));
  spark(sun, 249, tone * (4 * glow));
  flare(sun, 249 + 186 * sunrise, tone * (9 * glow), -.11f);
  for (int i = 0; i < 9; i++)
    spark(sun + (center - sun) * (.36f + i * .215f), 23 + i * i * 1.59f,
          stellar(i * .119f) * (.024f * glow), 1);
  if (t > 11) {
    float dist = ease(11.f, 16, t);
    V front = {-1550 + 2510 * dist, 1800 - 1260 * dist, 0};
    planet(front, 110 + 282 * dist, .12f, .4f, -.96f, t, true);
  }
}
