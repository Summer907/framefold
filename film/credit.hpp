#pragma once
#include <math.h>

// Small single-stroke title face, drawn into the final RGB frame. Coordinates
// are in a 20 x 24 em. The full stop has its own advance and ink weight.
namespace credit {
const char text[] = "MADE BY GPT-6.3 ASTRA";
struct Point {
  float x, y;
};
struct Letter {
  char code;
  const char *strokes;
};
const Letter letters[] = {{'M', "AYAAKOUAUY"},
                          {'A', "AYKAUY EQPQ"},
                          {'D', "AYAAIAOBSDUFVJVOVTQXMYAY"},
                          {'E', "SAAAAYSY AMQM"},
                          {'B', "AYAAKAPBRDRIQKLMAM LMRMTOTUQXNYAY"},
                          {'Y', "AAKMUA KMKY"},
                          {'G', "TEQBKAEBCDAGAPAUEXKYQXUTUNLN"},
                          {'P', "AYAALAPBTERJQMLNAN"},
                          {'T', "AAUA KAKY"},
                          {'-', "DNRN"},
                          {'6', "SDOBIAECEGBOBTEXKYQXTUTQQNLLFLBP"},
                          {'.', "KYKY"},
                          {'3', "BDFAOARDTJQLKMRNUTQXKYEXAU"},
                          {'S', "TEPBKAEBCDAGBJEMPNTRTUPXKYEXAU"},
                          {'R', "AYAALAPBTERJQMLNAN LNUY"}};
inline void draw(unsigned char *pixels, int w, float age, bool warm,
                 bool paper = false) {
  if (age <= 0)
    return;
  const float unit = w / 1920.f;
  float alpha = fminf(1, age / .78f);
  alpha = alpha * alpha * (3 - 2 * alpha);
  auto stroke = [&](Point a, Point b, float width, float luminance) {
    a = {a.x * unit, a.y * unit};
    b = {b.x * unit, b.y * unit};
    const float dx = b.x - a.x, dy = b.y - a.y,
                k = 1 / fmaxf(.000001f, dx * dx + dy * dy);
    for (int j = int(fminf(a.y, b.y) - width * unit - 1);
         j <= fmaxf(a.y, b.y) + width * unit + 1; j++)
      for (int i = int(fminf(a.x, b.x) - width * unit - 1);
           i <= fmaxf(a.x, b.x) + width * unit + 1; i++) {
        float x = i - a.x, y = j - a.y;
        float t = fminf(1, fmaxf(0, (x * dx + y * dy) * k));
        x -= dx * t;
        y -= dy * t;
        float f = alpha *
                  fminf(1, fmaxf(0, .5f + width * unit - sqrtf(x * x + y * y)));
        if (f <= 0)
          continue;
        auto p = pixels + 3 * (j * w + i);
        const float color[3] = {warm ? 255.f : 191.f, warm ? 218.f : 226.f,
                                warm ? 162.f : 255.f};
        for (int n = 0; n < 3; n++)
          p[n] += f * ((paper ? (n == 0   ? 164.f
                                 : n == 1 ? 58.f
                                          : 16.f)
                              : luminance * color[n]) -
                       p[n]);
      }
  };
  const float y = 828 + 10 * (1 - alpha);
  stroke({115, y + 12}, {174, y + 12}, .8f, .84f);
  for (int i = -1; i <= 1; i += 2) {
    stroke({169, y + 12}, {176, y + 12 + i * 6}, 1, .97f);
    stroke({176, y + 12 + i * 6}, {183, y + 12}, 1, .97f);
  }
  float x = 210;
  for (char ch : text) {
    if (!ch)
      break;
    if (ch == ' ') {
      x += 17;
      continue;
    }
    if (ch == '.')
      x -= 8;
    for (auto glyph : letters)
      if (ch == glyph.code) {
        Point prev{};
        bool start = true;
        for (const char *p = glyph.strokes; *p;) {
          if (*p == ' ') {
            start = true;
            p++;
            continue;
          }
          Point v = {x + (p[0] - 'A'), y + (p[1] - 'A')};
          if (!start)
            stroke(prev, v, ch == '.' ? 2.05f : 1.38f, 1);
          prev = v;
          start = false;
          p += 2;
        }
      }
    x += ch == '.' ? 20 : 29;
  }
}
} // namespace credit
