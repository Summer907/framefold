#pragma once
// Each pinion has a flexible quill and two asymmetric vanes. Bend, sweep and
// twist travel from the shoulder to the outer feathers with a delay.
const V copper{1, .134, .011}, honey{1, .47, .071}, blood{.88, .027, .009},
    plume{.011, .33, .53};
struct Firebird {
  float t, spread, lift, flap, yaw, pitch, roll, scale, power;
  Rotation turn, tip, bank;
  V center;
  RNG rng{369137};
  Firebird(float time)
      : t(time), spread(ease(24.25f, 27.83f, t)), lift(ease(23.35f, 26.92f, t)),
        flap((t - 26.76f) * 2.4f + .74f * sinf(1.31f * t)),
        yaw(.22f * sinf(t - 26) + .57f * bell((t - 30.47f) * 1.13f) -
            .21f * (1 - spread)),
        pitch(-.1f - .068f * sinf(flap) + .18f * ease(33.8f, 35.8f, t)),
        roll(.1f * sinf(t * 1.27f) - .24f * bell((t - 30.4f) * 1.05f)),
        scale((.19f + .655f * lift -
               .045f * lift * ease(0, -.9f, sinf(flap - 1.65f))) *
              (1 + .79f * bell((t - 30.52f) * 1.08f) +
               3.9f * sq(ease(34.08f, 36, t)))),
        power(ease(23.5f, 25.8f, t)), turn(yaw), tip(pitch), bank(roll),
        center({960 + 68 * sinf(.88f * t) * spread -
                    214 * bell((t - 30.49f) * 1.13f),
                839 - 334 * lift + 24 * cosf(flap) +
                    166 * bell((t - 30.47f) * 1.14f),
                0}) {}
  V projectPoint(V p) const {
    V q = bank.z(tip.x(turn.y(p)));
    return center + q * (scale / (1 - q.z * .00047f));
  }
  V wing(V p, int side) const {
    float h = p.x / 865;
    float angle = flap - h * 1.65f;
    float sweep = sin(angle);
    float fold = 1 - spread;
    float x = p.x * (1 - .76f * fold - .12f * sq(sweep) * h);
    float y = p.y * (.75f + .25f * spread) + fold * h * 485;
    y += (76 * sinf(flap) + 171 * sweep * h) * h * spread;
    float z = p.z - h * (188 * cosf(angle) + 438 * fold) +
              61 * sinf(h * 5 + flap) * h;
    return {side * x, y, z};
  }
  void stroke(V a, V b, V c, V d, float w, V color, float glow = 1,
              int count = 21, bool detail = false) {
    float base = rng() * tau;
    V tangent = d - a;
    float il = 1 / fmaxf(1, hypotf(tangent.x, tangent.y));
    V n = {-tangent.y * il, tangent.x * il, 0};
    V prior[56], shaft[56];
    int segments = detail ? 50 : 30;
    for (int i = 0; i <= segments; i++) {
      float u = float(i) / segments;
      shaft[i] = bez(a, b, c, d, u);
      prior[i] = projectPoint(shaft[i]);
      if (i > 0)
        line(prior[i - 1], prior[i],
             mix(honey, cream, u) * ((.18f + .96f * sq(u)) * glow * power));
    }
    for (int j = 0; j < count; j++) {
      float v = 2.f * j / (count - 1) - 1;
      float seed = rng(), f = rng(), phase = rng() * tau;
      V dye = mix(color, honey, sq(seed) * .62f);
      if (j == 0 || j == count - 1)
        dye = mix(color, cream, .36f);
      float energy =
          (.035f + .174f * sq(f) + .45f * (j == 0 || j == count - 1)) * power *
          glow;
      V prev = prior[0];
      for (int i = 1; i <= segments; i++) {
        float u = float(i) / segments;
        float s = 4 * u * (1 - u);
        float wave = sinf(u * 8 + phase + .97f * t);
        float offset =
            w * s * (v * (.82f + .16f * cosf(4 * u + base)) + .052f * wave);
        V p = projectPoint(shaft[i] + n * offset + V{0, 0, v * w * 1.31f * s});
        float g = glint((u - fract(.34f * t + seed)) * 21);
        line(prev, p, dye * (energy * (.27f + .92f * u + g * 2.8f)));
        if (i > 5 && rng() > .966f) {
          float spread = (.32f + .8f * u) * w;
          V sparkPos = p + V{rng.n(), rng.n(), 0} * spread * 1.42f * scale;
          float radius = .46f + 2.27f * sq(rng());
          spark(sparkPos, radius, dye * (.64f * glow * power));
        }
        prev = p;
      }
    }
    if (detail) {
      // Rows of fine barbs meet the quill at a shallow angle.
      for (int i = 4; i < 47; i++) {
        int j = i + 3;
        float q = j / 50.f;
        for (float f = -1; f <= 1; f += 2) {
          V p = projectPoint(shaft[j] + n * (f * 4 * q * (1 - q) * w * .85f));
          line(prior[i], p, color * ((.079f + .16f * rng()) * glow * power));
        }
      }
    }
  }
  void flight(int side) {
    // Primary, secondary and covert feathers overlap in three layers.
    for (int row = 0; row < 3; row++) {
      int count = row == 0 ? 19 : row == 1 ? 16 : 12;
      for (int i = 0; i < count; i++) {
        float u = i / float(count - 1), k = 1 - .23f * row, seed = rng(),
              sinU = sinf(pi * u);
        float endx = (868 - 477 * sq(u) + 88 * sinU) * k;
        float endy =
            (-396 + 639 * u - 70 * sq(u) + 23 * sinf(9 * u)) * k + 42 * row;
        float wind = 32 * sinf(flap * 1.3f - 5 * u) * u;
        V a = {38 + 252 * (1 - u) * k, -29 - 118 * (1 - u) + 103 * u,
               -56.f + 60 * row};
        V b = {327 * k - 134 * u, -277 + 308 * u + 63 * row, -32.f + 77 * row};
        V c = {endx * .78f, endy + 187 * (1 - u) + 63 * u,
               31 + 83 * row + 80 * sinU};
        V d = {endx + wind, endy + wind, -71 + 86 * row + 103 * sinU};
        V color = mix(blood, copper, .42f + .52f * seed);
        if (row == 1)
          color = mix(blood, fire, u);
        if (row == 2)
          color = mix(honey, cream, seed * .83f);
        float w = (row == 0 ? 35 : row == 1 ? 27 : 18) * (1 - .41f * u);
        stroke(wing(a, side), wing(b, side), wing(c, side), wing(d, side), w,
               color, .86f, 22, row == 0);
      }
    }
    for (int i = 0; i < 14; i++) {
      float u = i / 13.f;
      V a = wing({19, 5, 55}, side), b = wing({244, -258 + 90 * u, 92}, side);
      V c = wing({331 + 193 * u, -159 - 122 * u, 80}, side);
      V d = wing({499 + 329 * u, -201 - 254 * u - 19 * sinf(u * 12 + flap), 10},
                 side);
      stroke(a, b, c, d, 10 + 9 * u, i % 3 ? copper : honey, .52f, 9);
    }
  }
  void train() {
    for (int i = -7; i <= 7; i++) {
      float u = i / 7.f, f = fabsf(u), s = u < 0 ? -1 : 1,
            phase = t * 2.1f - 3 * f;
      float ay = sin(phase);
      float wave = 46 * ay;
      float span = (1 - .64f * (1 - lift));
      V a = {21 * u, 1 + 51 * rng.n(), -18};
      V b = {span * (112 * u + wave), 189 + 38 * ay, -112};
      V c = {span * (s * (370 * f + 216 * ay) + 54 * cosf(t)),
             288 + 294 * sq(1 - f) + wave, -249};
      V d = {span * (u * (520 + 142 * ay) + 99 * cosf(phase + f)),
             597 - 294 * sq(f) + 70 * cosf(phase), -450 + 166 * f};
      if (i % 3 == 0)
        d.y += 132;
      stroke(a, b, c, d, 18 + 14 * rng(),
             i % 3 == 0 ? plume : mix(blood, copper, rng()), .78f, 19, true);
      for (int k = 0; k < 2; k++) {
        V v = d + V{44 * s * cosf(phase + k), 49.f + 35 * k, -20};
        stroke(a, b, c + V{wave, 16, 45}, v, 6, honey, .53f, 5);
      }
    }
  }
  void head() {
    // A curved breast and swept-back crest, with the beak in profile.
    for (int i = 0; i < 33; i++) {
      float u = (i - 16) / 16.f, k = sqrtf(1 - sq(u));
      V a = {u * 25 - 8, 167 + 41 * u, -54};
      V b = {-59 + 149 * u, 7, 44 * k};
      V c = {-27 + 63 * u, -107, 57 + 66 * k};
      V d = {28 + 24 * u, -172 + 4 * u, 128};
      stroke(a, b, c, d, 5.5f, mix(blood, honey, k), .5f, 5);
    }
    for (int j = 0; j < 14; j++) {
      float u = j / 13.f;
      stroke({29, -169, 121}, {-53, -174 - 63 * u, 83},
             {-141 + 63 * u, -230, 11},
             {-111 + 74 * u, -281 + 31 * cosf(8 * u + t * 2), -61}, 5,
             j % 3 ? copper : cream, .65f, 6);
    }
    for (int i = 0; i < 24; i++) {
      float u = i / 23.f;
      stroke({6, -138, 126}, {-12, -236 + 98 * u, 137},
             {73, -222 + 49 * u, 135}, {81, -174 + u * 17, 113}, 5.6f,
             mix(honey, fire, u), .59f, 4);
    }
    for (int i = 0; i < 12; i++) {
      float u = i / 11.f;
      stroke({54, -173 + 18 * u, 123}, {88, -181 + 13 * u, 129},
             {117, -164 + 6 * u, 116}, {120 - 10 * u, -145, 112}, 2.1f, honey,
             .68f, 3);
    }
    V eye = projectPoint({58, -181, 141});
    spark(eye, 11 * scale, cream * (4 * power));
    star(eye, 18 * scale, frost * (2 * power), roll);
    for (int s = -1; s <= 1; s += 2)
      for (int i = 0; i < 8; i++) {
        float u = i / 8.f;
        stroke({6.f * s, -92, 98}, {s * (78 + 38 * u), -18, 77},
               {s * (48 + 21 * u), 91, 44}, {s * (4 + 68 * u), 140 + 81 * u, 0},
               9, mix(honey, cream, u), .64f, 7);
      }
  }
  void draw() {
    train();
    flight(-1);
    flight(1);
    head();
    // Shorter coverts bind the primaries into a single articulated shoulder.
    for (int s = -1; s <= 1; s += 2)
      for (int i = 0; i < 31; i++) {
        float u = i / 30.f, wind = 29 * cosf(flap - 3 * u);
        V a = {7.f * s, -52 + 56 * u, 74};
        V b = wing({134, -65 + 2 * wind + 84 * u, 117}, s);
        V c = wing({162 + 138 * u, -116 + 194 * u + wind, 54}, s);
        V d = wing({278 + 56 * u, -178 + 397 * u + wind, 46}, s);
        stroke(a, b, c, d, 17.7f, mix(honey, blood, u), .44f, 10);
      }
    for (int j = 0; j < 24; j++) {
      float f = j / 24.f;
      V a = {-11.f, -93, 81};
      V b = {-71 + 136 * f, -47, 100};
      V c = {-109 + 194 * f, 72, 59};
      V d = {-23 + 54 * f, 143 + 71 * rng(), -42};
      stroke(a, b, c, d, 9.6f, fire, .36f, 5);
    }
    V heart = projectPoint({-9, 0, 93});
    star(heart, 61 * scale, sunlight * power, -roll);
    spark(heart, 91 * scale, cream * (power * .51f));
    spark(center, 730 * scale, copper * (power * .016f));
    spark(center, 184 * scale, fire * (power * .13f));
    RNG random{563477};
    for (int i = 0; i < 19271; i++) {
      float side = i % 2 ? -1 : 1, u = random(), seed = random(),
            time = fract(random() + t * (.34f + .18f * seed));
      float x = (157 + 710 * u) * (1 + .36f * time),
            y = (u - .4f) * 338 + random.n() * 491 - 141 - time * 194;
      V p = projectPoint(wing({x, y, random.n() * 337}, side));
      float size = .39f + 2.6f * sq(seed);
      V c = mix(blood, cream, random()) *
            (power * sq(1 - time) * (.21f + 1.31f * seed));
      spark(p, size, c);
      if (i % 313 == 0)
        star(p, 17 * seed, c, roll);
    }
  }
};
void ignition(float t) {
  float up = ease(20.8f, 24.67f, t), fade = ease(28.2f, 24.65f, t);
  float energy = up * fade;
  float y = 770 + 235 * ease(21, 25.6f, t);
  float height = 102 + 740 * up;
  RNG rng{479461};
  for (int i = 0; i < 420; i++) {
    float a = rng() * tau, q = rng(), id = rng();
    V col = mix(i % 4 ? copper : plume, honey, id * .68f);
    V last;
    for (int j = 0; j <= 48; j++) {
      float u = j / 48.f, v = 1 - u;
      float radius = (v * v * v + .094f + .085f * sinf(u * 11 + 2 * t + q)) *
                     up * (180 + 423 * q);
      float angle = a + u * 3.1f + 1.39f * t;
      V p = {960 + cosf(angle) * radius,
             y - height * u + radius * .31f * sinf(angle) + 27 * (q - .5f), 0};
      if (j > 0)
        line(last, p, col * (energy * (.037f + .22f * sq(id)) * v));
      float z = fract(id + q * .1f + .51f * t);
      spark(p, 1 + 2 * id, col * (energy * glint((z - u) * 46) * 2.31f));
      last = p;
    }
  }
  spark({960, y, 0}, 550, fire * (energy * .4f));
  spark({960, y - height * .32f, 0}, 430, fire * (energy * .29f));
}
void rise(float t) {
  if (t <= 26.15f)
    lithography(t);
  if (t > 20.8f && t < 28.2f)
    ignition(t);
  if (t > 23.5f) {
    Firebird bird(t);
    bird.draw();
    lightDust(.84f * t, .29f * bird.power);
    spark(origin, 1670, V{.001, .003, .009} * bird.power);
    float pulse = ease(35.13f, 35.98f, t);
    spark(origin, 3360, white * (32 * pulse * pulse));
  }
  float strength = ease(23.9f, 27.2f, t) * ease(35.9f, 35.01f, t);
  for (int j = 0; j < W * H; j++)
    light[0].m[j] =
        light[0].m[j] * V{1, 1 - .23f * strength, 1 - .375f * strength};
  finish(1 - .1f * ease(20, 21, t) - .18f * strength);
}
