#include "studio.hpp"

const V palette[] = {blue, lilac, chartreuse, white, night, orange, silver};
V pigment(int i) { return palette[i % 7]; }

void aperture(float t) {
  float open = ramp(t, 0, 2.5f), dive = ramp(t, 3.4f, 7.9f);
  flat = 1 - ramp(t, .03f, 1.3f);
  clearColor = paper;
  float angle = open * (1 - ramp(t, 2.5f, 5.5f));
  Frame hub = Frame()
                  .move(4.65f * (1 - open), .13f * (1 - open),
                        -1.1f * open + 14.3f * dive)
                  .rz(-.56f * angle)
                  .ry(.88f * angle)
                  .rx(-.39f * angle)
                  .rz(.36f * t * open);
  float expand = open * (1 - .66f * ramp(t, 2.2f, 5));
  for (int j = 0; j < 5; j++) {
    float radius = 3.57f - j * .57f;
    Frame wheel = hub.move(0, 0, expand * (j - 2) * 1.24f)
                      .rz((j % 2 ? 1 : -1) * open * t * (.62f + j * .13f));
    V color[] = {blue, night, lilac, blue, chartreuse};
    if (j == 1) {
      ring(wheel, radius, .53f, .67f, night, tau, 160, .022f, 80, paper);
    } else {
      ring(wheel, radius, .54f, .65f, color[j], tau, 144);
      int count = j == 4 ? 8 : 4;
      for (int i = 0; i < count; i++) {
        Frame arm = wheel.rz(tau * i / count);
        if (j == 2 || j == 0)
          ring(arm.move(0, 0, .045f), radius, .547f, .655f,
               j == 2 ? night : lilac, pi * .21f, 22);
        if (j > 0)
          disk(arm.move(radius, 0, .33f), .096f, .028f, j == 4 ? night : white,
               20);
      }
    }
  }
  float launch = ramp(t, 3.2f, 4.32f);
  Frame core = hub.move(0, 0, expand * 3 + launch * 3);
  sphere(core, .96f * (1 - launch * .999f), orange, 64);
  for (int i = 0; i < 18; i++) {
    Frame arm = hub.rz(tau * i / 18).move(3.1f, 0, -.22f).ry(-expand * .4f);
    float radius = .155f * expand;
    if (radius > .004f)
      sphere(arm.move(open * (1.22f + .45f * sinf(i * 5 + t * 3)), 0, .22f),
             radius, i % 3 ? night : orange, 20);
  }
  // Each gate in the tunnel is a physical annulus with its own phase.
  if (t > 0) {
    for (int j = 0; j < 19; j++) {
      float p = t * 1.65f + j * .41f;
      float dist = 3.45f + j * 1.36f;
      float flare = 1.28f * (1 - ramp(t, 2, 5));
      Frame guide = hub.move(.61f * sinf(j * .46f + t),
                             .53f * cosf(.75f * j + t), -dist - 23 * (1 - open))
                        .rz(p)
                        .rx(.16f * sinf(p));
      float r = 2.23f + flare + .49f * sinf(.74f * j + 2 * t);
      V c[] = {night, blue, lilac, chartreuse, blue, white};
      ring(guide, r, .63f, .7f, c[j % 6], tau, 80, .044f, j % 4 == 1 ? 40 : 0);
      for (int k = 0; k < 3; k++)
        ring(guide.rz(k * tau / 3).move(0, 0, .04f), r, .64f, .72f,
             c[(j + 2) % 6], 1.03f, 20);
    }
  }
}
void helix(float t) {
  clearColor = {.83f, .83f, .955f};
  float pull = ramp(t, 0, 4), spin = ramp(t, 3.5f, 7.7f);
  Frame root = Frame()
                   .move(-.65f + 1.2f * pull, 1.85f * (1 - pull),
                         7.45f - 8.35f * pull + 2.12f * spin)
                   .rz(-.74f + .54f * t)
                   .ry(1.28f - .165f * t)
                   .rx(-.25f - .46f * sinf(t * .82f))
                   .rz(t * .84f);
  const int count = 204;
  for (int i = 0; i < count; i++) {
    float u = (i + .5f) / count;
    float theta = u * tau;
    float wave = .5f + .5f * sinf(4 * theta - t * 2.65f);
    float width = 1.52f + .77f * wave;
    float twist = theta * 3.5f + t * 1.35f + .82f * sinf(theta * 5 - 2.68f * t);
    Frame plank =
        root.rz(theta).move(3.28f, 0, .74f * sinf(theta * 3 + t * 2)).ry(twist);
    V color[] = {blue, blue, lilac, white, night, chartreuse};
    box(plank, width, .078f, 1.29f, color[(i / 17) % 6], .028f);
    sphere(plank.move(width * .5f + .076f, 0, 0), .063f, i % 2 ? white : orange,
           10);
  }
  for (int j = 0; j < 3; j++) {
    Frame arm = root.rz(t * 1.88f + j * tau / 3);
    float height = .74f * sinf((t * 1.88f + j * tau / 3) * 3 + t * 2);
    sphere(arm.move(3.28f, 0, height + 1.65f), .47f,
           j == 0   ? orange
           : j == 1 ? chartreuse
                    : silver,
           44);
  }
  sphere(root, .97f + spin * .41f, silver, 64);
  ring(root.ry(t), 1.73f, .13f, .15f, night, tau, 112, .07f);
}
void orrery(float t) {
  float release = ramp(t, .2f, 4.6f);
  clearColor = mix(V{.045f, .041f, .12f}, V{.17f, .14f, .41f}, ramp(t, 2, 8));
  float turn = ramp(t, 4.7f, 8);
  Frame axis = Frame()
                   .move(.85f * cosf(t * 1.13f), .42f * sinf(t * 1.66f),
                         6.7f - 8.8f * release + 4 * turn)
                   .rz(.54f * t)
                   .ry(-1.38f + t * .41f)
                   .rx(.22f + .87f * sinf(t * .76f));
  for (int i = 0; i < 7; i++) {
    float r = 2.01f + .406f * i;
    Frame g = axis.ry(t * .93f + i * (.54f - .36f * turn))
                  .rx(i * 1.15f + t * .45f)
                  .rz(.62f * t + .3f * i);
    ring(g, r, .074f + .033f * (i % 2), .155f, i % 2 ? white : silver, tau, 144,
         .037f);
    ring(g, r, .265f, .285f, pigment(i), pi * 1.13f, 88, .055f,
         i == 4 ? 32 : 0);
    sphere(g.move(-r, 0, 0), .16f + .033f * i, pigment(i + 2), 30);
    sphere(g.move(r, 0, 0), .16f + .019f * i, pigment(i + 5), 24);
  }
  for (int n = 0; n < 2; n++)
    for (int i = 0; i < 24; i++) {
      float phi = tau * i / 24;
      Frame petal =
          axis.ry(pi * n)
              .rz(phi + .83f * t)
              .move(.93f, 0, .28f)
              .ry(-1.27f + release * 1.63f + .44f * cosf(t * 3 + phi * 3));
      box(petal.move(.511f, 0, .2f), 1.18f, .2f, .195f, i % 3 ? blue : lilac,
          .08f);
    }
  sphere(axis, 1.17f, chartreuse, 80);
  // A moving field of brightly painted bearings gives the orbit a depth
  // reference.
  for (int i = 0; i < 350; i++) {
    float a = hash(3 * i) * tau + .18f * t;
    V v = radial(5.85f + hash(3 * i + 1) * 14, a, hash(3 * i + 2) * 18 - 13);
    sphere(Frame().shift(v), .026f + .125f * hash(i + 93), pigment(i), 12);
  }
}
void bar(Frame f, float x1, float y1, float x2, float y2, float w, float d,
         V color) {
  float dx = x2 - x1, dy = y2 - y1;
  box(f.move((x1 + x2) * .5f, (y1 + y2) * .5f, 0).rz(atan2f(dy, dx)),
      sqrtf(dx * dx + dy * dy), w, d, color, .045f);
}
void dateSculpture(float t) {
  clearColor = mix(V{.17f, .14f, .41f}, paper, ramp(t, 0, 1.35f));
  float land = ramp(t, 0, 5), finish = ramp(t, 5.4f, 7.55f);
  flat = finish;
  eye += 86 * finish;
  focal = H * eye * .1f;
  Frame base = Frame()
                   .move(0, .95f * finish, -1.35f * (1 - land))
                   .rx(-.84f * (1 - land))
                   .ry(.65f * (1 - land))
                   .rz(-.24f * (1 - land));
  for (int i = 0; i < 4; i++) {
    float dx = (i - 1.5f) * 4.13f;
    float rest = ramp(t, .24f * i, 4 + .37f * i);
    float spread = 1 - rest;
    Frame digit = base.move(dx * (1 - .7f * spread), (i % 2 ? 3 : -3) * spread,
                            spread * (3.9f - 1.3f * i))
                      .ry(spread * 4.2f)
                      .rz(spread * (i % 2 ? 1 : -1));
    for (int j = 0; j < 3; j++) {
      float a = tau * (i * 3 + j) / 12;
      Frame f =
          digit.shift(radial(spread * 6, a, spread * (2 + hash(5 * i + j) * 3)))
              .rx((i % 2 ? -1 : 1) * spread * (2 + j * 2))
              .rz(spread * 4.4f * j);
      if (i == 0 || i == 2) {
        if (!j)
          ring(f.move(0, .61f, 0), 1.235f, 1.27f, .89f, i == 0 ? blue : night,
               pi, 84, .031f, i == 2 ? 36 : 0);
        if (j == 1)
          bar(f, -1.48f, -1.91f, 1.47f, .94f, 1.16f, .875f,
              i == 0 ? blue : lilac);
        if (j == 2)
          box(f.move(0, -1.91f, .019f), 3.77f, 1.13f, .9f,
              i == 0 ? night : blue);
      } else if (i == 1) {
        if (j < 2)
          ring(f.move(0, .48f * (j ? -1 : 1), 0).rz(j * pi), 1.27f, 1.22f, .93f,
               j ? blue : chartreuse, pi, 84);
        else
          for (int k = -1; k <= 1; k += 2)
            box(f.move(1.27f * k, 0, 0), 1.22f, 1.01f, .93f, chartreuse);
      } else {
        if (!j)
          box(f.move(0, 1.91f, 0), 3.77f, 1.14f, .92f, blue);
        if (j == 1)
          bar(f, -1.05f, -2.18f, 1.21f, 1.67f, 1.21f, .83f, night);
        if (j == 2)
          sphere(f.move(1.11f, -1.77f, 0), .696f, orange, 64);
      }
    }
  }
  for (int i = 0; i < 170; i++) {
    V v = radial(2 + hash(i + 26) * 13, hash(i + 5) * tau + t * .26f,
                 hash(i + 45) * 10 - 7);
    Frame confetti = Frame().shift(v).ry(i + t * 3).rz(i - t * 2);
    float s = (1 - ramp(t, 3 + hash(i) * 2, 6)) * (.06f + hash(i + 19) * .31f);
    if (s > .004f)
      box(confetti, s, .55f * s, .23f * s, pigment(i + 4));
  }
}
void frame(float t) {
  memset(pixels, 0, sizeof(Sample) * W * H);
  eye = 15;
  focal = H * 1.5f;
  flat = 0;
  if (t < 8)
    aperture(t);
  else if (t < 16)
    helix(t - 8);
  else if (t < 24)
    orrery(t - 16);
  else
    dateSculpture(t - 24);
  // Cross the lens on musical downbeats. Motion and perspective carry through
  // the cut.
  for (int j = 1; j <= 3; j++) {
    float u = (t - j * 8) / .54f;
    if (fabsf(u) < 1) {
      V pos = {4.35f * u,
               (j == 1   ? 1.f
                : j == 2 ? -1.f
                         : .15f) *
                   2.1f * u,
               13.34f - .56f * square(u)};
      Frame wipe = Frame().shift(pos);
      sphere(wipe, 1.255f, j == 1 ? orange : j == 2 ? chartreuse : blue, 84);
    }
  }
  lighting();
}
int main(int argc, char **argv) {
  if (argc < 4)
    return 1;
  W = atoi(argv[1]);
  H = W * 9 / 16;
  image = (unsigned char *)malloc(W * H * 3);
  pixels = (Sample *)malloc(W * H * sizeof(Sample));
  if (argc == 4) {
    frame(atof(argv[2]));
    FILE *file = fopen(argv[3], "wb");
    fprintf(file, "P6\n%d %d\n255\n", W, H);
    fwrite(image, 1, W * H * 3, file);
    fclose(file);
  } else
    for (int i = atoi(argv[2]); i < atoi(argv[3]); i++) {
      frame(float(i) / atof(argv[4]));
      fwrite(image, 1, W * H * 3, stdout);
    }
}
