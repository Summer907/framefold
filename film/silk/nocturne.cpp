#include "butterfly.hpp"
#include "garden.hpp"
#include "swarm.hpp"

// The title shot is periodic. The static poster is its first frame.
void cover(float seconds) {
  float a = tau * seconds / 8, wind = sinf(a), light = sinf(2 * a);
  float fold = .36f + .11f * wind + .13f * sq(sinf(a * 1.5f));
  atmosphere(.74f * wind, .712, .475, .53, rose, 0);
  dust(.65f * wind, 1370, 520, 1.37);
  wake(3 + .8f * wind, 1325, 833, 1.18, -.246);
  glitter(light, 1320, 510, 433, 1.3);
  Butterfly({{1310 + 9 * wind, 555 + 9 * light, 0},
             375,
             .38f + .029f * wind,
             .09f,
             -.12f + .07f * light,
             fold,
             2 + wind,
             1,
             1,
             .15f * light},
            .69f * wind)
      .draw(895);
  finish(.96f);
}
// Landing on the heart of the dahlia.
V route(float t) {
  float k = ease(12.6f, 15.8f, t) * (1 - ease(19.7f, 23.5f, t));
  return {960 + k * 286 * sinf(t * 1.48f),
          527 + k * (-203 + 51 * cosf(t * 1.75f)), 0};
}
void pollen(float t, float strength) {
  RNG r{214};
  for (int i = 0; i < 3400; i++) {
    float f = r(), g = r.n(), h = r.n();
    V p = route(t - 1.3f * f);
    p.x += g * (88 + 450 * f);
    p.y += f * 650 + h * (82 + 240 * f);
    float k = sq(1 - f) * strength;
    spark(p, 1 + 2 * r(),
          mix(ember, cream, r()) * (k * (.08f + sq(sinf(6 * t + g * 25)))));
  }
}

void expose(float t) {
  float dawn = ease(30.1f, 34.5f, t);
  float night = ease(9, 15, t) * (1 - dawn);
  float center = 1 - ease(.4f, 3.65f, t);
  float spread = ease(3.15f, 6.1f, t);
  float emergence = ease(4.45f, 5.88f, t);
  V axis = {960 + center * 429 + dawn * 371, 527 + 12 * cosf(t * 2), 0};
  atmosphere(t, axis.x / 1920, .5f, .66f, mix(rose, V{.09f, .45f, .84f}, night),
             night);
  dust(t, axis.x, 536, 1.47);
  if (t < 6) {
    wake(3 + t * .54f, 1355 - 380 * (1 - center), 817, .96f * (1 - spread),
         -.23f);
    glitter(t, axis.x, 535, 320 + spread * 300, 1.1f * (1 - emergence));
    spindle(t, axis, .87f + t * .075f + sq(spread) * 1.65f, spread,
            1 - emergence);
  }
  float fly = ease(12, 15.75f, t);
  float garden = fly * (1 - ease(21.4f, 24.15f, t));
  if (garden > 0)
    field(t, 835 * (t - 14) + 76 * sq(t - 14), garden, .19f * sinf(t * 1.6f));
  float flowerTime = ease(20.4f, 25.6f, t);
  if (t > 20.4f && t < 28.5f) {
    float spin = t - 22;
    float radius = 70 + flowerTime * 446 + ease(25, 28.5f, t) * 875;
    flower({960, 530, 0}, radius, -.8f * (1 - flowerTime), .33f * sinf(t),
           spin * .32f, flowerTime,
           ease(20.4f, 22.9f, t) * (1 - ease(25.3f, 28.5f, t)), 64, t, 2);
  }
  if (t > 4.45f && t < 24.4f) {
    float pull = 1 - ease(5.4f, 10.25f, t);
    float beat = t * 2.25f + (t < 14 ? sq(fmaxf(0, t - 11)) * 1.32f
                                     : 11.88f + 7.92f * (t - 14));
    float flap = ease(9.6f, 13, t);
    float fold = .25f + pull * .69f + flap * (.2f - .84f * cosf(beat));
    float size = (372 + 1810 * powf(pull, 2) + 17 * sinf(t)) *
                 (1 - fly * .59f) * (1 - ease(21.5f, 24.35f, t) * .9f);
    float alive = 1 - ease(22.3f, 24.39f, t);
    if (garden > 0)
      pollen(t, garden);
    V pos = route(t) + V{-pull * size * .36f,
                         pull * size * .19f + sinf(beat) * 26 * flap, 0};
    Butterfly(
        {pos, size,
         .16f * sinf(t) - pull * .82f + garden * .49f * cosf(t * 1.48f),
         .16f - .46f * pull - fly * .67f,
         .13f * sinf(t * .76f) + pull * .54f + garden * .49f * sinf(t * 1.48f),
         fold, beat * .28f, 1, emergence * alive * (1 - fly * .51f),
         -flap * sinf(beat)},
        t)
        .draw();
    if (t > 6 && fly < 1) {
      wake(t, 960, 911, ease(6, 10, t) * 1.15f * (1 - fly), .14f, 1.9f);
      glitter(t, 960, 530, 453, 1.4f * (1 - fly) * ease(6, 8, t));
    }
  }
  if (t > 24.35f && t < 33.84f)
    swarm(t);
  if (dawn > 0) {
    glitter(t, 1314, 481, 403, dawn * .85f);
    float f = ease(31.46f, 35.92f, t);
    wake(3 + t * .21f, 1323, 884, dawn, -.19f);
    flower({1430, 994, 0}, 422 * f, 1.025f, -.22f, t * .18f, .95f, f * .8f, 46,
           t, 6);
    V p = V{960, 536, 0} + V{362, -67, 0} * f;
    float beat = (t - 31.25f) * 6.57f;
    Butterfly({p, 50 + 245 * f, -.5f + .86f * f, .32f, .54f,
               .61f + .64f * (1 - f) * sinf(beat), t, 1,
               ease(31.48f, 33.19f, t), cosf(beat) * (1 - f)},
              t)
        .draw();
  }
}
void render(float t) {
  if (t < 0) {
    cover(-t - 1);
    return;
  }
  bool motion =
      W >= 1600 && ((t > 3.3f && t < 8.3f) || (t > 11.9f && t < 23.3f) ||
                    (t > 25.1f && t < 33.6f));
  if (motion) {
    expose(t - .0052f);
    expose(t + .0052f);
    finish(.5f, t - 32.8f);
  } else {
    expose(t);
    finish(1, t - 32.8f);
  }
}
int main(int argc, char **argv) {
  if (argc < 3)
    return 1;
  int width = atoi(argv[1]);
  if (width < 512 || width > 7680 || width % 16)
    return 1;
  init(width);
  if (argc == 3)
    render(atof(argv[2]));
  else
    for (int i = atoi(argv[2]); i < atoi(argv[3]); i++)
      render(argc > 4 ? -1 - i / 24.f : i / 24.f);
}
