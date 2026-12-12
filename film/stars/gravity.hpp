#pragma once
// An artistic thin-lens model. One emitter is sampled through three paths.
// The underside appears as a compressed, inverted arc below the photon ring.
V disk(float u, float v, float t, float energy) {
  float d = sqrtf(u * u + v * v);
  if (d < 1.25f || d > 8.8f)
    return {};
  float turn = (t - 15) * 1.4f / (.5f + .42f * d);
  float angle = (u * cosf(turn) + v * sinf(turn)) / d;
  V tex = gas.at(angle * .9f + .07f * sinf(2 * d), .24f * d - 1.22f);
  float fall = 1 / (1 + sq((d - 1.46f) * 1.43f));
  float rim = bell((d - 1.56f) * 5.1f);
  float doppler = 1.17f - .75f * u / d;
  return (tex * (.71f + .36f * rim) + V{.18, .049, .008} +
          white * (.35f * rim)) *
         V{1, .62f * doppler, .53f * doppler} *
         (.83f * energy * doppler * (.43f + fall) * ease(1.25, 1.53, d) *
          ease(8.8, 2.1, d) * (.28f + 1.54f * fall));
}
void horizon(float t) {
  float age = t - 16;
  float ignition = ease(15.98, 18, t) * ease(25.44f, 24.44f, t);
  float bend = ease(20, 25.35, t);
  float roll = .037f - .18f * age + .013f * age * age + 1.94f * bend;
  float radius = 392 - 123 * ease(16, 20.8, t) + 181 * ease(20.88, 24, t) +
                 1167 * sq(ease(23, 25.45, t));
  float tilt = .18f + .078f * sinf(age * .84f);
  V aim =
      center + V{145 * sinf(age * .72f), -55 * sinf(age * .8f), 0} * (1 - bend);
  Rotation rot(-roll);
  background(t, -.16f - .026f * age, -.143f + roll, .97f, .72f);
  for (int j = 0; j < H; j++) {
    V p = rot.z({-aim.x, j / px - aim.y, 0}) * (1 / radius);
    V step = rot.z({1 / (px * radius), 0, 0});
    for (int i = 0; i < W; i++, p += step) {
      V &c = light[0].m[j * W + i];
      float x = p.x, y = p.y, r2 = sq(x) + sq(y), r = sqrtf(r2);
      if (r < 1)
        c = {};
      else if (r < 9.4f) {
        float b = 1 - 1 / r2;
        float mag = .51f + .49f * ease(.04f, -.12f, y);
        float u = x * b, v = y * b / (tilt * mag);
        c = c * ease(1, 1.9, r) + disk(u, v, t, .87f * mag * ignition);
        float arc = (b * r) / (y < 0 ? .36f : .18f);
        c += gold * (.059f * ignition * bell(arc));
      }
      float w = (r - 1) * radius;
      if (fabsf(w) < 165) {
        V glow = mix(ice, V{1, .36, .07}, ignition);
        c += glow *
             ((bell(w / 5) * .58f + bell(w / 34) * .048f) * (.61f + ignition));
        c += cream * (ignition *
                      (bell(w * .71f) * 2.1f + bell((w - 11) * .59f) * .42f));
      }
      if (y > 0) {
        float v = y / tilt;
        if (v < 8.8f)
          c += disk(x, v, t, ignition * ease(0, .58f, v));
      }
    }
  }
  // Fine points above the luminous face of the disk move at Keplerian speeds.
  RNG rng{77362};
  Rotation turn(roll);
  for (int i = 0; i < 12700; i++) {
    float seed = rng(), id = rng(), q = rng(), height = rng.n();
    float r = 1.3f + sq(q) * 4.9f;
    float a = seed * tau - age * 1.7f / (r * sqrtf(r));
    V d = {cosf(a) * r, sinf(a) * tilt * r + .095f * height, 0};
    if (d.y < 0)
      continue;
    float weight =
        ignition * ease(0, .12, d.y) * sq(id) * (.4f + 4 * sq(height));
    spark(aim + turn.z(d) * radius, .56f + id * 1.6f, cream * weight);
  }
}
void crossing(float t) {
  float p = ease(23.71, 27.98, t), fade = ease(31.7, 28.1, t);
  float gain = p * fade;
  float t0 = t - 23.5f;
  float path = .13f * t0 + .058f * sq(t0) + .035f * sq(t0) * t0;
  float stretch = (.006f + .131f * sq(p)) * fade;
  RNG rng{246196};
  Rotation roll(.44f * t0);
  for (int i = 0; i < 14300; i++) {
    float z = fract(rng() - path * .19f);
    float seed = rng(), a = tau * rng(), b = rng(), size = rng();
    V d = roll.z({cosf(a), sinf(a), 0});
    float l = (1 + 1010 * seed);
    float k = l / (.025f + z);
    if (k > 1550)
      continue;
    V head = center + d * k, tail = center + d * (l / (.025f + z + stretch));
    V c = mix(mix(ember, cream, b), mix(azure, ice, b), ease(24, 26.6, t)) *
          (gain * ease(1, .8, z) * (.071f + sq(sq(size)) * 1.53f));
    line(head, tail, c);
    spark(head, 1 + size * 2, c);
  }
  float blast = bell((t - 28) * 2.5f);
  spark(center, 1140, ice * (gain * .42f + blast * 2));
  spark(center, 2700, ice * (blast * 10));
  flare(center, 520, ice * (gain * 4), t);
}
