// Short film "short_pants" — Telescope Mystery, 65.45 s, 12 shots.
// Voice: hady-raie-sljvoqm0b (Arabic, 65.45 s). Captions follow short_pants_timing.txt.
// Scene builds the world for each shot; lengths live in short_pants_timing.txt.

#include "kit.h"
#include <cmath>
using namespace rk;

namespace {

// ---------------------------------------------------------------- small helpers
double flashAt(double t, double f) {
  static const double left[] = {1.0, 0.62, 0.34, 0.15, 0.05};
  int n = (int)std::floor((t - f) * 30.0 + 1e-6);
  return t < f || n > 4 ? 0.0 : left[n];
}

std::shared_ptr<Actor> addActor(World& w, const std::string& who, vec3 at, double base = 0.0) {
  auto a = w.keep(std::make_shared<Actor>(who, ActorOpt{.at = at, .base = base}));
  w.add(a->node);
  return a;
}

// ---------------------------------------------------------------- the field world
std::shared_ptr<World> telescopeWorld() {
  auto w = std::make_shared<World>("fieldNight");
  w->sun({0.1, 0.1, -1.0});
  breathe(*w, {.place = "field", .time = "night"});
  Mat grass = surf("#224422", {.pattern = Pat::Grass});
  Mat earth = surf("#553333", {.pattern = Pat::Dirt});
  N set = group();
  set->add(box({700, 0.4, 700}, {0, -0.2, 0}, grass));
  rng r(4);
  for (int i = 0; i < 50; i++) {
    double s = 0.08 + 0.2 * r();
    auto m = mesh(sphereGeo(1, 9, 6), earth, {(r() < 0.5 ? -1.0 : 1.0) * (2.6 + 9.0 * r()), s * 0.2, 1.0 - 40.0 * r()});
    m->scl = {s * 1.4, s * 0.8, s};
    m->rot = euler(0.0, r() * 6.0, 0.0);
    set->add(m);
  }
  // 4 telescope units (simple poles represented by actors)
  for (int i = 0; i < 4; i++) {
    double a = i * 2.0 * PI / 4.0;
    auto tp = std::make_shared<Actor>("telescope", ActorOpt{.at = {(r() < 0.5 ? -1.0 : 1.0) * 8.0, 0.0, -8.0 + i * 4.0}, .base = 0.0});
    w->add(tp->node);
  }
  // Microwave in distance
  auto mw = std::make_shared<Actor>("microwave", ActorOpt{.at = {-5.0, 0.0, -3.0}, .base = 0.0});
  w->add(mw->node);
  w->add(bake(set));
  w->nearShadow = {{0, 0, -1}, 20};
  w->farShadow = {{0, 0, -100}, 200, 800};
  return w;
}

// ---------------------------------------------------------------- shots
std::shared_ptr<World> scopeInitShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {0.0, 0.0, -3.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.3, .dur = 0.12, .face = "spot", .gaze = vec2{-0.5, 0.0}});
  a->key({.t = 0.5, .dur = 0.1, .face = "wonder", .gaze = vec2{0.0, 0.0}});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.5, 5.0}, .look = vec3{0.0, 1.0, -3.0}, .fov = 58, .creep = 0.08}});
  return w;
}

std::shared_ptr<World> signalShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {0.0, 0.0, -2.5}, -0.2);
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.4, .dur = 0.14, .face = "spot", .gaze = vec2{-0.7, 0.1}, .yaw = 0.3});
  a->key({.t = 0.7, .dur = 0.14, .face = "shock", .pop = 1.0, .yaw = -0.5});
  a->key({.t = 1.0, .dur = 0.16, .face = "nervous", .sweat = 1.0, .yaw = 0.2});
  a->live(*w);
  w->tick([=](double t, World& q) { q.flash = 0.3 * flashAt(t, 0.7); });
  w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, 4.5}, .look = vec3{0.0, 1.0, -2.5}, .fov = 64, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> monitorShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {-1.5, 0.0, -4.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.5, .dur = 0.1, .face = "spot", .gaze = vec2{0.5, -0.2}});
  a->key({.t = 1.0, .dur = 0.12, .face = "relieved", .yaw = -0.3});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-1.0, 1.5, 4.0}, .look = vec3{-0.5, 1.0, -4.0}, .fov = 62, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> hypothesisShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {2.0, 0.0, -3.5});
  a->key({.t = 0.0, .dur = 0.0, .face = "think", .pose = "relaxed"});
  a->key({.t = 0.6, .dur = 0.14, .face = "spot", .gaze = vec2{0.3, 0.4}, .yaw = -0.3});
  a->key({.t = 1.2, .dur = 0.16, .face = "happy", .yaw = 0.3});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {2.5, 1.5, 3.5}, .look = vec3{0.0, 1.0, -3.5}, .fov = 60, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> kitchenShot() {
  auto w = telescopeWorld();
  Mat plaster = surf("#e8dcc0"), steel = surf("#b8c0c8", {.metal = 0.7});
  N set = group();
  // Original format: box({size}, {centre}, material)
  set->add(box({3.0, 2.6, 0.3}, {0.0, 1.3, -2.5}, plaster));
  set->add(box({0.6, 0.06, 0.5}, {0.0, 0.78, -1.1}, steel));
  w->add(set);
  auto a = addActor(*w, "iva", {0.0, 0.0, -1.5});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.5, .dur = 0.1, .face = "spot", .gaze = vec2{-0.5, 0.0}});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.5, 1.5, 0.5}, .look = vec3{0.0, 1.0, -1.5}, .fov = 60, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> microwaveShot() {
  auto w = telescopeWorld();
  // Add microwave actor at position
  auto mw = std::make_shared<Actor>("microwave", ActorOpt{.at = {0.0, 0.0, -1.0}, .base = 0.0});
  w->add(mw->node);
  auto a = addActor(*w, "iva", {1.0, 0.0, -2.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "pockets"});
  a->key({.t = 0.3, .dur = 0.08, .face = "spot", .gaze = vec2{-0.5, 0.2}});
  a->key({.t = 0.5, .dur = 0.12, .face = "happy", .yaw = 0.3});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {1.5, 1.5, 0.5}, .look = vec3{0.0, 1.0, -2.0}, .fov = 62, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> doorShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {-2.0, 0.0, -3.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.2, .dur = 0.06, .face = "shock", .pop = 1.0});
  a->key({.t = 0.3, .dur = 0.14, .ease = "back", .pose = "armsUp", .lean = -5.0});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-1.5, 1.5, 3.5}, .look = vec3{-0.5, 1.0, -3.0}, .fov = 64, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> escapeShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {3.0, 0.0, -2.5});
  a->key({.t = 0.0, .dur = 0.0, .face = "panic", .pose = "wobbly"});
  a->key({.t = 0.001, .dur = 2.0, .ease = "linear", .at = vec3{-2.0, 0.0, -2.5}, .walk = 1});
  a->key({.t = 2.1, .dur = 0.1, .face = "terror"});
  a->live(*w);
  w->camera = [](double t, Camera& c) { double x = 3.0 - (5.0 / 2.1) * t; c.pos = {x + 0.5, 1.35, 1.4}; c.lookAt({x, 1.15, -2.5}); c.fov = 70.0; };
  return w;
}

std::shared_ptr<World> revealShot() {
  auto w = telescopeWorld();
  w->tick([=](double t, World& q) { q.flash = 0.5 * flashAt(t, 1.35); });
  auto a = addActor(*w, "iva", {0.0, 0.0, -1.5});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.4, .dur = 0.1, .face = "spot", .gaze = vec2{-0.8, 0.0}});
  a->key({.t = 0.55, .dur = 0.14, .face = "shock", .pop = 1.0});
  a->key({.t = 1.0, .dur = 0.16, .face = "nervous", .sweat = 1.0, .lean = 0.0});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.5, 3.0}, .look = vec3{0.0, 1.0, -1.5}, .fov = 64, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> perplexShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {-2.5, 0.0, -3.5});
  a->key({.t = 0.0, .dur = 0.0, .face = "nervousPeak", .sweat = 1.0, .shake = 1.2});
  a->key({.t = 0.6, .dur = 0.14, .ease = "back", .yaw = 0.4, .tilt = 5.0});
  a->key({.t = 1.2, .dur = 0.14, .ease = "back", .yaw = -0.4, .tilt = -5.0});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-2.0, 1.5, 4.0}, .look = vec3{-1.0, 1.0, -3.5}, .fov = 62, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> conclusionShot() {
  auto w = telescopeWorld();
  auto a = addActor(*w, "iva", {0.0, 0.0, -2.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "deadpan", .pose = "pockets"});
  a->key({.t = 0.5, .dur = 0.12, .face = "thoughtful", .gaze = vec2{0.0, 0.0}});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.5, 3.5}, .look = vec3{0.0, 1.0, -2.0}, .fov = 60, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> fadeShot() {
  auto w = telescopeWorld();
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.5, 5.0}, .look = vec3{0.0, 1.0, -3.0}, .fov = 58, .creep = 0.08}});
  return w;
}

}  // namespace

RK_SCENE(short_pants) {
  Film f = joinShots({
      {"scope_init", 1.80, scopeInitShot},
      {"signal", 2.10, signalShot},
      {"monitor", 1.65, monitorShot},
      {"hypothesis", 2.05, hypothesisShot},
      {"kitchen", 2.30, kitchenShot},
      {"microwave", 2.15, microwaveShot},
      {"door", 0.95, doorShot},
      {"escape", 2.25, escapeShot},
      {"reveal", 2.00, revealShot},
      {"perplex", 1.95, perplexShot},
      {"conclusion", 2.10, conclusionShot},
      {"fade", 1.70, fadeShot},
  });
  f.captions = {};
  return f;
}