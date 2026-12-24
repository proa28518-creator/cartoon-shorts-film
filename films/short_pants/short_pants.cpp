// Short film "short_pants" — the exploding trousers, 60.56 s, 28 shots.
// Voice: hady-raie-n96bdtbmf.wav (Arabic, 60.56 s). Captions follow words.json of بنطلونات انفجرت.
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

N trousers(Mat cloth) {
  N g = group();
  Mat belt = surf("#2f3a52");
  g->add(box({0.50, 0.10, 0.06}, {0.0, 0.0, 0.0}, cloth));
  g->add(box({0.50, 0.035, 0.062}, {0.0, 0.03, 0.0}, belt));
  g->add(box({0.19, 0.76, 0.05}, {-0.145, -0.43, 0.0}, cloth));
  g->add(box({0.19, 0.76, 0.05}, {0.145, -0.43, 0.0}, cloth));
  return g;
}

N bigFlower(vec3 at, double s = 1.0) {
  Mat stem = surf("#4e7a2e"), petal = surf("#f4cf24", {.emit = 0.15}), core = surf("#e8a51a");
  N g = group();
  g->add(mesh(cylinderGeo(0.02 * s, 0.03 * s, 0.8 * s, 8), stem, {at.x, at.y + 0.4 * s, at.z}));
  for (int i = 0; i < 8; i++) {
    double a = i * 2.0 * PI / 8.0;
    g->add(mesh(sphereGeo(0.06 * s, 10, 8), petal, {at.x + 0.11 * s * std::cos(a), at.y + 0.86 * s, at.z + 0.11 * s * std::sin(a)}));
  }
  g->add(mesh(sphereGeo(0.07 * s, 10, 8), core, {at.x, at.y + 0.88 * s, at.z}));
  return g;
}

void addFlowers(World& w, int n, double x0, double x1, double z0, double z1, double scale = 1.0) {
  Mat stem = surf("#4e7a2e"), petal = surf("#f2c81e", {.rough = 0.8});
  rng r(7);
  std::vector<Put> stems, heads;
  for (int i = 0; i < n; i++) {
    double x = x0 + (x1 - x0) * r(), z = z0 + (z1 - z0) * r(), h = (0.32 + 0.3 * r()) * scale;
    stems.push_back({.p = {x, h * 0.5, z}, .s = h});
    heads.push_back({.p = {x, h + 0.05 * scale, z}, .s = scale * (0.8 + 0.5 * r())});
  }
  w.add(many(cylinderGeo(0.012, 0.018, 1.0, 6), stem, stems, false));
  w.add(many(sphereGeo(0.07, 8, 6), petal, heads, false));
}

N cowProp(vec3 at, double turn = 0.0) {
  Mat white = surf("#f2efe6"), black = surf("#2a2a2e"), pink = surf("#e8a8a8");
  N g = group();
  g->add(box({1.4, 0.75, 0.65}, {0.0, 0.95, 0.0}, white, {.r = 0.12}));
  g->add(box({0.5, 0.5, 0.66}, {0.35, 1.05, 0.01}, black, {.r = 0.06}));
  g->add(box({0.5, 0.45, 0.5}, {-0.75, 1.15, 0.0}, white, {.r = 0.1}));
  g->add(box({0.2, 0.18, 0.42}, {-1.02, 1.02, 0.0}, pink, {.r = 0.05}));
  for (double x : {-0.5, 0.5}) for (double z : {-0.22, 0.22}) g->add(box({0.13, 0.65, 0.13}, {x, 0.32, z}, white));
  g->pos = at;
  g->rot = euler(0.0, turn, 0.0);
  return g;
}

N milkCan(vec3 at) {
  Mat steel = surf("#b8c0c8", {.metal = 0.7, .rough = 0.35});
  N g = group();
  g->add(mesh(cylinderGeo(0.22, 0.24, 0.55, 20), steel, {0.0, 0.3, 0.0}));
  g->add(mesh(cylinderGeo(0.26, 0.26, 0.06, 20), steel, {0.0, 0.6, 0.0}));
  g->add(mesh(cylinderGeo(0.14, 0.14, 0.1, 20), steel, {0.0, 0.68, 0.0}));
  g->pos = at;
  return g;
}

N sprayerProp(vec3 at) {
  Mat steel = surf("#c2c8cf", {.metal = 0.6, .rough = 0.4}), red = surf("#c0392b");
  N g = group();
  g->add(mesh(cylinderGeo(0.18, 0.2, 0.5, 16), steel, {at.x, at.y + 0.3, at.z}));
  g->add(mesh(cylinderGeo(0.08, 0.08, 0.15, 12), red, {at.x, at.y + 0.62, at.z}));
  g->add(bar({at.x + 0.1, at.y + 0.4, at.z}, {at.x + 0.55, at.y + 0.65, at.z + 0.1}, 0.025, steel, true));
  return g;
}

// ---------------------------------------------------------------- the farm
std::shared_ptr<World> farmWorld(bool withFlowers = true, int flowerCount = 160, bool withLine = false, bool withHouse = true) {
  auto w = std::make_shared<World>("golden");
  w->sun({0.7, 0.4, 0.5});
  breathe(*w, {.place = "field", .time = "morning"});
  Mat grass = surf("#6f8a35", {.pattern = Pat::Grass});
  Mat earth = surf("#a9794a", {.pattern = Pat::Dirt});
  Mat wood = surf("#6b4d36", {.pattern = Pat::Planks});
  Mat rock = surf("#8b8f94", {.pattern = Pat::Rock});
  N set = group();
  rng r(4);
  set->add(box({700, 0.4, 700}, {0, -0.2, 0}, grass));
  set->add(box({2.4, 0.4, 300}, {-0.4, -0.185, -140}, earth));
  for (int i = 0; i < 26; i++) {
    double z = 1.0 - i * 2.6;
    set->add(box({0.14, 1.15, 0.14}, {2.1, 0.57, z}, wood));
    if (i) for (double y : {0.45, 0.9}) set->add(box({0.06, 0.12, 2.6}, {2.1, y, z + 1.3}, wood));
  }
  for (int i = 0; i < 30; i++) {
    double s = 0.12 + 0.3 * r();
    auto m = mesh(sphereGeo(1, 9, 6), rock, {(r() < 0.5 ? -1.0 : 1.0) * (2.6 + 9.0 * r()), s * 0.2, 1.0 - 40.0 * r()});
    m->scl = {s * 1.4, s * 0.8, s};
    m->rot = euler(0.0, r() * 6.0, 0.0);
    set->add(m);
  }
  if (withHouse) {
    Mat plaster = surf("#e8dcc0", {.pattern = Pat::Siding, .w = 0.5, .h = 0.25});
    Mat roof = surf("#8a3a2a", {.pattern = Pat::Block, .w = 0.8, .h = 0.4});
    Mat glass = surf("#bfe4ff", {.emit = 0.7});
    set->add(box({5.0, 2.6, 0.3}, {4.6, 1.3, -7.6}, plaster));
    set->add(box({5.6, 0.25, 1.6}, {4.6, 2.72, -7.7}, roof));
    set->add(box({0.9, 1.7, 0.12}, {3.2, 0.85, -7.44}, wood));
    set->add(box({1.0, 0.9, 0.12}, {5.6, 1.7, -7.44}, glass));
    for (double x : {5.1, 5.6, 6.1}) set->add(box({0.06, 0.96, 0.14}, {x, 1.7, -7.42}, wood));
    for (double y : {1.25, 1.7, 2.15}) set->add(box({1.06, 0.06, 0.14}, {5.6, y, -7.42}, wood));
  }
  if (withLine) {
    set->add(box({0.1, 2.2, 0.1}, {-2.4, 1.1, -4.4}, wood));
    set->add(box({0.1, 2.2, 0.1}, {1.6, 1.1, -4.4}, wood));
    set->add(bar({-2.4, 2.12, -4.4}, {1.6, 2.12, -4.4}, 0.03, surf("#d8c9a0"), true));
  }
  w->add(bake(set));
  for (int i = 0; i < 9; i++) w->add(tree({(i % 2 ? 1.0 : -1.0) * (4.5 + 5.0 * r()), 0, -6.0 - 8.0 * i}, {.h = 5.0 + 2.0 * r(), .seed = i + 2.0, .detail = i < 2 ? 0.8 : 0.4}));
  if (withFlowers) addFlowers(*w, flowerCount, -8.0, -3.0, -14.0, -2.0);
  w->nearShadow = {{0, 0, -1}, 14};
  w->farShadow = {{0, 0, -40}, 130, 420};
  return w;
}

// ---------------------------------------------------------------- the room
std::shared_ptr<World> roomWorld() {
  auto w = std::make_shared<World>("office");
  breathe(*w, {.place = "room"});
  Mat paint = surf("#7d8fb0"), floor = surf("#8a5a3c", {.pattern = Pat::Planks, .w = 1.8, .h = 0.16}), wood = surf("#9a6a42", {.pattern = Pat::Planks, .w = 1.6, .h = 0.2}), dark = surf("#3a2a28"), white = surf("#f2ead8");
  N set = group();
  set->add(box({9, 0.2, 9}, {0, -0.1, 0}, floor));
  set->add(box({9, 0.14, 0.05}, {0, 0.07, -2.17}, white));
  set->add(wall(-4.5, 4.5, 0, 4.4, -2.2, {{0.75, 1.0, 2.1, 2.5}}, 0.2, paint));
  for (double x : {0.75, 1.425, 2.1}) set->add(box({0.07, 1.57, 0.08}, {x, 1.75, -2.18}, white));
  for (double y : {1.0, 1.75, 2.5}) set->add(box({1.42, 0.07, 0.08}, {1.425, y, -2.18}, white));
  set->add(box({1.5, 1.55, 0.05}, {1.425, 1.75, -2.6}, surf("#bfe4ff", {.emit = 0.85})));
  set->add(box({0.7, 0.75, 0.6}, {-1.35, 0.375, -1.1}, dark, {.r = 0.03}));
  set->add(box({0.42, 0.34, 0.05}, {-1.35, 0.48, -0.78}, surf("#ff8a2a", {.emit = 1.0})));
  set->add(box({0.5, 0.06, 0.5}, {-1.35, 0.78, -1.1}, surf("#5a5f66")));
  set->add(box({1.9, 0.07, 0.85}, {0.2, 0.76, -0.2}, wood, {.r = 0.02}));
  for (double x : {-0.65, 1.05}) for (double z : {-0.52, 0.12}) set->add(box({0.07, 0.74, 0.07}, {x, 0.37, z}, dark));
  w->add(bake(set));
  w->lamps = {{{-1.25, 0.65, -0.6}, hex("#ffb45e"), 0.85, 5}};
  w->nearShadow = {{0, 0.5, 0}, 10};
  return w;
}

// ---------------------------------------------------------------- shots
std::shared_ptr<World> pantsBangShot() {
  auto w = roomWorld();
  auto a = addActor(*w, "gus", {0.1, 0.0, -0.35});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.5, .dur = 0.08, .face = "spot", .gaze = vec2{-0.8, 0.0}});
  a->key({.t = 0.58, .dur = 0.06, .face = "shock", .pop = 1.0});
  a->key({.t = 0.64, .dur = 0.16, .ease = "back", .pose = "armsUp", .lean = -6.0});
  a->key({.t = 1.3, .dur = 0.16, .face = "nervous", .pose = "relaxed", .lean = 0.0, .sweat = 1.0, .shake = 1.0});
  a->blink({0.45, 1.25});
  a->live(*w);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  tr->pos = {0.35, 0.80, 0.12};
  tr->rot = euler(PI / 2.0, 0.0, 0.2);
  auto star = std::make_shared<Star>(8, true);
  w->add(star->node);
  w->tick([=](double t, World& q) { q.flash = 0.45 * flashAt(t, 0.58); });
  w->lateTick([=](double t, World& q) { star->show(flashAt(t, 0.58), {-0.55, 0.9, -0.85}, 1.5, q, 0.12); });
  w->camera = cameraPath({{.t = 0, .p = {0.45, 1.45, 2.35}, .look = vec3{0.0, 1.2, -0.35}, .fov = 66, .creep = 0.12}});
  return w;
}

std::shared_ptr<World> throwOutShot() {
  auto w = roomWorld();
  auto a = addActor(*w, "gus", {0.85, 0.0, -1.15});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.55, .dur = 0.12, .pose = "point", .yaw = -0.2});
  a->key({.t = 0.85, .dur = 0.14, .ease = "back", .pose = "wave", .yaw = -0.35});
  a->key({.t = 1.35, .dur = 0.16, .face = "deadpan", .pose = "pockets", .yaw = 0.0});
  a->blink({0.5, 1.3});
  a->live(*w);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  w->tick([=](double t, World& q) {
    double u = clamp((t - 0.9) / 0.8);
    tr->pos = mix(vec3{0.95, 1.15, -1.2}, vec3{1.45, 1.9, -3.4}, u);
    tr->pos.y += 0.5 * std::sin(PI * u);
    tr->rot = euler(u * 4.0, 0.3, u * 2.0);
    tr->visible = t > 0.15;
  });
  w->camera = cameraPath({{.t = 0, .p = {0.25, 1.5, 1.9}, .look = vec3{0.85, 1.25, -1.2}, .fov = 68, .creep = 0.08}});
  return w;
}

std::shared_ptr<World> notAloneShot() {
  auto w = farmWorld(false, 0, true, true);
  for (double x : {-1.7, -0.5, 0.7}) {
    auto tr = trousers(surf("#4a6fa5"));
    w->add(tr);
    tr->pos = {x, 2.1, -4.4};
  }
  auto a = addActor(*w, "gus", {1.0, 0.0, -2.2}, -0.35);
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "pockets"});
  a->key({.t = 0.35, .dur = 0.08, .face = "spot", .gaze = vec2{-0.6, 0.1}});
  a->key({.t = 0.55, .dur = 0.18, .ease = "back", .yaw = -0.6, .tilt = -3.0});
  a->key({.t = 1.0, .dur = 0.12, .face = "nervous", .sweat = 0.7, .shake = 0.8});
  a->blink({0.3});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.7, 1.5, 0.9}, .look = vec3{-0.1, 1.55, -4.4}, .fov = 68, .creep = 0.12}});
  return w;
}

std::shared_ptr<World> othersShot() {
  auto w = farmWorld(false, 0, false, true);
  auto leo = addActor(*w, "leo", {-0.75, 0.0, -1.6});
  auto max = addActor(*w, "max", {0.7, 0.0, -1.6});
  leo->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  max->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "pockets"});
  leo->key({.t = 0.9, .dur = 0.08, .face = "spot", .gaze = vec2{0.3, -0.2}});
  leo->key({.t = 1.05, .dur = 0.06, .face = "shock", .pop = 1.0});
  leo->key({.t = 1.12, .dur = 0.16, .ease = "back", .pose = "armsUp", .lean = -5.0});
  leo->key({.t = 2.0, .dur = 0.16, .face = "nervousPeak", .sweat = 1.0, .shake = 1.2});
  max->key({.t = 1.15, .dur = 0.08, .face = "spot", .gaze = vec2{-0.8, -0.1}});
  max->key({.t = 1.3, .dur = 0.06, .face = "shock", .pop = 0.8});
  max->key({.t = 1.38, .dur = 0.16, .ease = "back", .pose = "armsUp", .lean = 4.0});
  leo->blink({0.85, 1.95});
  max->blink({1.25});
  leo->live(*w);
  max->live(*w);
  auto star = std::make_shared<Star>(8, true);
  w->add(star->node);
  w->tick([=](double t, World& q) { q.flash = 0.35 * flashAt(t, 1.05); });
  w->lateTick([=](double t, World& q) { star->show(flashAt(t, 1.05), {-0.75, 0.8, -1.6}, 1.4, q, 0.12); });
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.45, 1.45}, .look = vec3{0.0, 1.15, -1.6}, .fov = 68, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> onFireShot() {
  auto w = farmWorld(false, 0, false, false);
  auto a = addActor(*w, "leo", {0.0, 0.0, -1.2});
  a->key({.t = 0.0, .dur = 0.0, .face = "shock", .pose = "armsUp", .lean = -4.0});
  a->key({.t = 0.35, .dur = 0.14, .ease = "back", .pose = "wobbly", .lean = 5.0});
  a->key({.t = 0.75, .dur = 0.14, .ease = "back", .pose = "armsUp", .lean = -5.0});
  a->key({.t = 1.2, .dur = 0.14, .face = "nervousPeak", .sweat = 1.0, .shake = 1.4});
  a->blink({0.5});
  a->live(*w);
  w->lamps.push_back({{0.0, 0.45, -1.0}, hex("#ff7a1a"), 1.2, 5});
  w->tick([=](double t, World& q) { if (!q.lamps.empty()) q.lamps.back().k = 1.0 + 0.5 * std::sin(22.0 * t); });
  w->camera = cameraPath({{.t = 0, .p = {0.6, 1.45, 1.1}, .look = vec3{0.0, 1.15, -1.2}, .fov = 68, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> clotheslineShot() {
  auto w = farmWorld(false, 0, true, true);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  tr->pos = {-0.45, 2.1, -4.4};
  Mat sm = surf("#9aa0a8", {.opacity = 0.55, .blend = Blend::Alpha});
  std::vector<N> puffs;
  for (int i = 0; i < 7; i++) {
    auto p = mesh(sphereGeo(0.09, 8, 6), sm, {0.0, 0.0, 0.0});
    w->add(p);
    puffs.push_back(p);
  }
  w->tick([=](double t, World& q) {
    for (size_t i = 0; i < puffs.size(); i++) {
      double u = std::fmod(t * 0.5 + i * 0.14, 1.0);
      puffs[i]->pos = {-0.45 + 0.12 * std::sin(u * 6.0 + i), 1.85 + 1.1 * u, -4.4};
      double s = 0.4 + 1.3 * u;
      puffs[i]->scl = {s, s, s};
      puffs[i]->visible = t > 0.25;
    }
  });
  auto gus = addActor(*w, "gus", {1.6, 0.0, -2.6}, -0.4);
  gus->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "pockets"});
  gus->key({.t = 0.9, .dur = 0.08, .face = "spot", .gaze = vec2{-0.7, 0.2}});
  gus->key({.t = 1.1, .dur = 0.18, .ease = "back", .yaw = -0.5, .tilt = -3.0});
  gus->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.1, 1.45, -1.2}, .look = vec3{-0.4, 1.8, -4.4}, .fov = 66, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> whatMakesShot() {
  auto w = farmWorld(false, 0, false, true);
  auto a = addActor(*w, "gus", {0.0, 0.0, -1.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "suspicious", .pose = "think"});
  a->key({.t = 0.55, .dur = 0.16, .gaze = vec2{0.2, 0.3}, .yaw = 0.3, .tilt = 4.0});
  a->key({.t = 1.15, .dur = 0.16, .gaze = vec2{-0.3, 0.2}, .yaw = -0.3, .tilt = -4.0});
  a->key({.t = 1.7, .dur = 0.1, .face = "deadpan", .gaze = vec2{0.0, 0.0}});
  a->blink({0.5, 1.1, 1.65});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.3, 1.5, 1.0}, .look = vec3{0.0, 1.42, -1.0}, .fov = 66, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> sunEyeShot() {
  auto w = farmWorld(false, 0, false, true);
  auto a = addActor(*w, "gus", {0.0, 0.0, -1.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "suspicious", .pose = "pockets"});
  a->key({.t = 0.25, .dur = 0.16, .ease = "back", .gaze = vec2{0.2, -0.8}, .pitch = -0.35, .tilt = -4.0});
  a->key({.t = 0.95, .dur = 0.14, .face = "deadpan", .gaze = vec2{-0.2, 0.0}, .pitch = 0.0, .tilt = 3.0});
  a->blink({0.2, 0.9});
  a->live(*w);
  auto star = std::make_shared<Star>(10, true);
  w->add(star->node);
  w->lateTick([=](double t, World& q) { star->show(0.8, {2.5, 4.5, -9.0}, 1.6, q, 0.1); });
  w->camera = cameraPath({{.t = 0, .p = {0.45, 1.4, 1.3}, .look = vec3{0.1, 1.5, -1.1}, .fov = 68, .creep = 0.08}});
  return w;
}

std::shared_ptr<World> flowerShot() {
  auto w = farmWorld(true, 200, false, true);
  w->add(bigFlower({-0.1, 0.0, -1.2}, 1.4));
  auto a = addActor(*w, "gus", {1.1, 0.0, -2.6}, -0.4);
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "pockets"});
  a->key({.t = 1.1, .dur = 0.14, .face = "happy", .tilt = 4.0});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.25, 0.8, 0.2}, .look = vec3{-0.05, 0.95, -1.2}, .fov = 62, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> poisonShot() {
  auto w = farmWorld(true, 180, false, true);
  w->add(cowProp({-1.6, 0.0, -3.2}, 0.6));
  w->add(cowProp({0.9, 0.0, -4.0}, -0.5));
  auto a = addActor(*w, "gus", {0.4, 0.0, -1.2}, -0.2);
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.7, .dur = 0.1, .face = "spot", .gaze = vec2{-0.5, -0.1}});
  a->key({.t = 0.95, .dur = 0.18, .ease = "back", .yaw = -0.5, .tilt = -3.0});
  a->key({.t = 1.7, .dur = 0.14, .face = "sad", .tilt = 4.0});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {1.9, 1.4, 0.8}, .look = vec3{-0.4, 1.15, -3.0}, .fov = 68, .creep = 0.08}});
  return w;
}

std::shared_ptr<World> meadowsShot() {
  auto w = farmWorld(true, 600, false, false);
  w->camera = cameraPath({{.t = 0, .p = {2.6, 1.8, 1.2}, .look = vec3{-1.0, 0.8, -8.0}, .fov = 68, .creep = -0.1}});
  return w;
}

std::shared_ptr<World> crazyShot() {
  auto w = farmWorld(true, 120, false, true);
  auto g = addActor(*w, "gus", {-0.8, 0.0, -1.3});
  auto l = addActor(*w, "leo", {0.75, 0.0, -1.3});
  g->key({.t = 0.0, .dur = 0.0, .face = "nervousPeak", .pose = "armsUp", .sweat = 1.0, .shake = 1.2});
  l->key({.t = 0.0, .dur = 0.0, .face = "panic", .pose = "armsUp", .sweat = 0.8, .shake = 1.2});
  g->key({.t = 0.5, .dur = 0.14, .ease = "back", .yaw = 0.4, .tilt = 6.0});
  l->key({.t = 0.6, .dur = 0.14, .ease = "back", .yaw = -0.4, .tilt = -6.0});
  g->live(*w);
  l->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.45, 1.3}, .look = vec3{0.0, 1.15, -1.3}, .fov = 68, .creep = 0.12}});
  return w;
}

std::shared_ptr<World> milkShot() {
  auto w = farmWorld(true, 100, false, true);
  w->add(milkCan({0.6, 0.0, -1.0}));
  w->add(cowProp({-1.4, 0.0, -2.8}, 0.4));
  auto a = addActor(*w, "leo", {-0.1, 0.0, -1.0});
  a->key({.t = 0.0, .dur = 0.0, .face = "sad", .pose = "slump"});
  a->key({.t = 0.8, .dur = 0.16, .face = "tired", .tilt = 5.0});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.3, 1.45, 1.1}, .look = vec3{0.1, 1.15, -1.2}, .fov = 68, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> governmentShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  breathe(*w, {.place = "city", .time = "day"});
  w->add(cityStreet());
  w->add(parked({{-9, 0, 4.35, 0, "#1f4fa8", "sedan"}, {7, 0, 4.35, 0, "#8a1a26", "estate"}}));
  auto ivy = addActor(*w, "ivy", {-0.9, WALK_Y, 7.4}, PI);
  auto gus = addActor(*w, "gus", {-2.3, WALK_Y, 7.4}, PI - 0.7);
  ivy->key({.t = 0.0, .dur = 0.0, .face = "talk", .pose = "relaxed", .talk = "calm"});
  ivy->key({.t = 0.6, .dur = 0.16, .yaw = 0.2, .tilt = 4.0});
  ivy->key({.t = 1.1, .dur = 0.14, .pose = "point", .yaw = 0.35, .tilt = -2.0});
  ivy->key({.t = 1.9, .dur = 0.16, .pose = "handOnHip", .yaw = -0.1, .tilt = 3.0});
  ivy->key({.t = 2.5, .dur = 0.1, .face = "smug", .talk = "off"});
  gus->key({.t = 0.0, .dur = 0.0, .face = "deadpan", .pose = "pockets"});
  gus->key({.t = 1.2, .dur = 0.14, .face = "suspicious", .tilt = 4.0});
  gus->key({.t = 2.2, .dur = 0.14, .face = "relieved", .pose = "relaxed"});
  ivy->blink({0.7, 2.45});
  gus->blink({1.1, 2.15});
  ivy->live(*w);
  gus->live(*w);
  w->nearShadow = {{-1, 0.5, 7}, 12};
  w->camera = cameraPath({{.t = 0, .p = {-0.2, 1.45, 4.6}, .look = vec3{-0.95, 1.3, 7.4}, .fov = 68, .creep = 0.14}});
  return w;
}

std::shared_ptr<World> sprayShot() {
  auto w = farmWorld(true, 200, false, true);
  auto a = addActor(*w, "gus", {-1.4, 0.0, -2.0}, PI / 2);
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "point"});
  a->key({.t = 0.001, .dur = 1.9, .ease = "linear", .at = vec3{0.6, 0.0, -2.0}, .walk = 1});
  a->key({.t = 1.95, .dur = 0.12, .face = "happy", .pose = "relaxed"});
  a->live(*w);
  w->add(sprayerProp({-1.5, 0.0, -2.6}));
  Air air = airFor({.place = "field", .time = "morning", .weather = "rain", .strength = 0.45}, w->look);
  breathe(*w, air);
  w->camera = cameraPath({{.t = 0, .p = {0.4, 1.45, 1.0}, .look = vec3{-0.6, 1.15, -2.2}, .fov = 68, .creep = 0.08}});
  return w;
}

std::shared_ptr<World> sprayWideShot() {
  auto w = farmWorld(true, 400, false, false);
  auto gus = addActor(*w, "gus", {-3.0, 0.0, -2.2}, PI / 2);
  auto leo = addActor(*w, "leo", {-3.5, 0.0, -4.4}, PI / 2);
  auto ivy = addActor(*w, "ivy", {-2.4, 0.0, -6.6}, PI / 2);
  gus->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "point"});
  leo->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "point"});
  ivy->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "point"});
  gus->key({.t = 0.001, .dur = 2.4, .ease = "linear", .at = vec3{1.8, 0.0, -2.2}, .walk = 1});
  leo->key({.t = 0.001, .dur = 2.4, .ease = "linear", .at = vec3{1.3, 0.0, -4.4}, .walk = 1});
  ivy->key({.t = 0.001, .dur = 2.4, .ease = "linear", .at = vec3{2.3, 0.0, -6.6}, .walk = 1});
  gus->live(*w);
  leo->live(*w);
  ivy->live(*w);
  Air air = airFor({.place = "field", .time = "golden", .weather = "rain", .strength = 0.6}, w->look);
  breathe(*w, air);
  w->camera = cameraPath({{.t = 0, .p = {2.8, 1.8, 1.2}, .look = vec3{-0.8, 1.0, -4.2}, .fov = 68, .creep = 0.06}});
  return w;
}

std::shared_ptr<World> sprayPantsShot() {
  auto w = farmWorld(true, 160, true, true);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  tr->pos = {-0.45, 2.1, -4.4};
  auto a = addActor(*w, "gus", {1.5, 0.0, -2.4}, PI / 2);
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "point"});
  a->key({.t = 0.001, .dur = 2.8, .ease = "linear", .at = vec3{2.3, 0.0, -2.4}, .walk = 1});
  a->live(*w);
  Air air = airFor({.place = "field", .time = "morning", .weather = "rain", .strength = 1.1}, w->look);
  breathe(*w, air);
  w->camera = cameraPath({{.t = 0, .p = {0.15, 1.5, -1.3}, .look = vec3{-0.35, 1.75, -4.4}, .fov = 64, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> evaporateShot() {
  auto w = farmWorld(false, 0, true, true);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  tr->pos = {-0.45, 2.1, -4.4};
  Mat st = surf("#dfeaf5", {.opacity = 0.45, .blend = Blend::Alpha});
  std::vector<N> puffs;
  for (int i = 0; i < 8; i++) {
    auto p = mesh(sphereGeo(0.07, 8, 6), st, {0.0, 0.0, 0.0});
    w->add(p);
    puffs.push_back(p);
  }
  w->tick([=](double t, World& q) {
    for (size_t i = 0; i < puffs.size(); i++) {
      double u = std::fmod(t * 0.7 + i * 0.125, 1.0);
      puffs[i]->pos = {-0.45 + 0.1 * std::sin(u * 6.0 + i), 1.8 + 1.0 * u, -4.4};
      double s = 0.35 + 1.1 * u;
      puffs[i]->scl = {s, s, s};
    }
  });
  w->camera = cameraPath({{.t = 0, .p = {0.05, 1.45, -1.6}, .look = vec3{-0.45, 1.8, -4.4}, .fov = 62, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> hiddenShot() {
  auto w = farmWorld(false, 0, true, true);
  Mat cloth = surf("#3f5f92", {.pattern = Pat::Planks, .w = 0.25, .h = 0.25});
  w->add(box({1.0, 1.4, 0.08}, {0.0, 1.6, -1.2}, cloth, {.r = 0.02}));
  Mat glint = surf("#ffe9a0", {.emit = 1.0});
  std::vector<N> dots;
  rng r(9);
  for (int i = 0; i < 14; i++) {
    auto d = mesh(sphereGeo(0.018, 6, 5), glint, {(r() - 0.5) * 0.8, 1.6 + (r() - 0.5) * 1.1, -1.15});
    w->add(d);
    dots.push_back(d);
  }
  w->tick([=](double t, World& q) {
    for (size_t i = 0; i < dots.size(); i++) {
      double s = 0.6 + 0.6 * std::sin(t * 4.0 + i * 1.3);
      dots[i]->scl = {s, s, s};
    }
  });
  w->camera = cameraPath({{.t = 0, .p = {0.2, 1.6, -0.2}, .look = vec3{0.0, 1.6, -1.2}, .fov = 58, .creep = 0.12}});
  return w;
}

std::shared_ptr<World> oxygenShot() {
  auto w = farmWorld(false, 0, false, false);
  std::vector<N> flames;
  for (int i = 0; i < 5; i++) {
    auto f = mesh(coneGeo(0.14, 0.45, 12), surf(i % 2 ? "#ffd24a" : "#ff7a1a", {.emit = 1.0, .side = Side::Double}), {-0.3 + i * 0.15, 0.35, -1.2});
    w->add(f);
    flames.push_back(f);
  }
  w->tick([=](double t, World& q) {
    for (size_t i = 0; i < flames.size(); i++) {
      double s = 0.8 + 0.35 * std::sin(20.0 * t + i * 1.4);
      flames[i]->scl = {1.0, s, 1.0};
    }
  });
  auto a = addActor(*w, "gus", {0.9, 0.0, -1.6}, -0.4);
  a->key({.t = 0.0, .dur = 0.0, .face = "surprised", .pose = "pockets"});
  a->key({.t = 0.8, .dur = 0.12, .face = "spot", .gaze = vec2{-0.6, -0.2}});
  a->live(*w);
  w->lamps.push_back({{0.0, 0.5, -1.1}, hex("#ff8a2a"), 1.3, 5});
  w->camera = cameraPath({{.t = 0, .p = {0.4, 1.4, 1.2}, .look = vec3{0.0, 0.75, -1.2}, .fov = 66, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> sulfurShot() {
  auto w = farmWorld(false, 0, true, true);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  tr->pos = {-0.45, 2.1, -4.4};
  auto star = std::make_shared<Star>(8, true);
  w->add(star->node);
  w->lateTick([=](double t, World& q) {
    double u = clamp(t / 2.4);
    star->show(0.35 + 0.55 * u, mix(vec3{1.6, 1.1, -2.2}, vec3{-0.3, 1.65, -4.1}, u), 0.35 + 0.5 * u, q, 0.1);
  });
  auto a = addActor(*w, "gus", {1.3, 0.0, -2.5}, -0.4);
  a->key({.t = 0.0, .dur = 0.0, .face = "suspicious", .pose = "pockets"});
  a->key({.t = 1.6, .dur = 0.14, .face = "nervous", .sweat = 0.8, .shake = 0.8});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.1, 1.5, -1.5}, .look = vec3{-0.45, 1.8, -4.4}, .fov = 62, .creep = 0.12}});
  return w;
}

std::shared_ptr<World> heaterShot() {
  auto w = roomWorld();
  auto a = addActor(*w, "gus", {0.0, 0.0, -0.55});
  a->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "relaxed"});
  a->key({.t = 0.5, .dur = 0.14, .pose = "tuck", .yaw = -0.5, .pitch = -0.2});
  a->key({.t = 1.3, .dur = 0.14, .face = "nervous", .sweat = 0.6, .shake = 0.6});
  a->blink({0.45, 1.25});
  a->live(*w);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  tr->pos = {-0.5, 1.0, -1.15};
  tr->rot = euler(0.25, 0.3, 0.6);
  w->tick([=](double t, World& q) { if (!q.lamps.empty()) q.lamps[0].k = 0.85 + 0.25 * std::sin(9.0 * t); });
  w->camera = cameraPath({{.t = 0, .p = {0.35, 1.5, 1.2}, .look = vec3{-0.4, 1.05, -1.1}, .fov = 66, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> boomShot() {
  auto w = roomWorld();
  auto a = addActor(*w, "gus", {0.4, 0.0, -0.3});
  a->key({.t = 0.0, .dur = 0.0, .face = "spot", .pose = "relaxed"});
  a->key({.t = 0.04, .dur = 0.06, .face = "shock", .pop = 1.0});
  a->key({.t = 0.1, .dur = 0.14, .ease = "back", .pose = "armsUp", .lean = -8.0});
  a->blink({0.0});
  a->live(*w);
  auto star = std::make_shared<Star>(10, true);
  w->add(star->node);
  auto wave = w->keep(std::make_shared<Shockwave>(ShockOpt{.at = {-0.5, 0.0, -1.0}, .start = 0.05, .speed = 26.0, .size = 9.0}));
  w->add(wave->node);
  const Kick kick{.at = 0.05, .power = 0.12};
  w->tick([=](double t, World& q) { q.flash = 0.55 * flashAt(t, 0.05); });
  w->lateTick([=](double t, World& q) { wave->show(t, q); star->show(flashAt(t, 0.05), {-0.5, 0.9, -1.0}, 2.0, q, 0.12); });
  w->camera = [=](double t, Camera& c) { c.pos = vec3{0.45, 1.45, 2.35} + kick(t); c.lookAt({0.0, 1.2, -0.35}, kick.roll(t)); c.fov = 66.0; };
  return w;
}

std::shared_ptr<World> runShot() {
  auto w = farmWorld(false, 0, false, true);
  auto a = addActor(*w, "gus", {-2.8, 0.0, -2.0}, PI / 2);
  a->key({.t = 0.0, .dur = 0.0, .face = "panic", .pose = "wobbly"});
  a->key({.t = 0.001, .dur = 1.6, .ease = "linear", .at = vec3{2.6, 0.0, -2.0}, .walk = 1});
  a->key({.t = 1.62, .dur = 0.1, .face = "terror"});
  a->live(*w);
  auto tr = trousers(surf("#4a6fa5"));
  w->add(tr);
  tr->pos = {-2.4, 0.55, -1.3};
  tr->rot = euler(1.2, 0.4, 0.8);
  w->camera = [](double t, Camera& c) { double x = -2.8 + (5.4 / 1.6) * t; c.pos = {x + 0.5, 1.35, 1.4}; c.lookAt({x, 1.15, -2.0}); c.fov = 70.0; };
  return w;
}

std::shared_ptr<World> learnShot() {
  auto w = farmWorld(true, 120, false, true);
  auto g = addActor(*w, "gus", {-0.7, 0.0, -1.4});
  auto l = addActor(*w, "leo", {0.6, 0.0, -1.4});
  g->key({.t = 0.0, .dur = 0.0, .face = "talk", .pose = "relaxed", .talk = "calm"});
  l->key({.t = 0.0, .dur = 0.0, .face = "suspicious", .pose = "pockets"});
  g->key({.t = 0.6, .dur = 0.14, .yaw = 0.3, .tilt = 3.0});
  l->key({.t = 0.8, .dur = 0.16, .face = "relieved", .pose = "relaxed", .tilt = 4.0});
  g->key({.t = 1.4, .dur = 0.12, .face = "happy", .talk = "off"});
  l->key({.t = 1.5, .dur = 0.12, .face = "happy"});
  g->blink({0.55, 1.35});
  l->blink({0.75, 1.45});
  g->live(*w);
  l->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.45, 1.3}, .look = vec3{0.0, 1.2, -1.4}, .fov = 68, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> goneShot() {
  auto w = farmWorld(false, 0, false, true);
  auto a = addActor(*w, "gus", {0.0, 0.0, -1.3});
  a->key({.t = 0.0, .dur = 0.0, .face = "happy", .pose = "hipsHands"});
  a->key({.t = 0.6, .dur = 0.14, .pose = "wave", .tilt = 4.0});
  a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.4, 1.5, 1.2}, .look = vec3{0.0, 1.25, -1.3}, .fov = 68, .creep = 0.1}});
  return w;
}

std::shared_ptr<World> flowerWideShot() {
  auto w = farmWorld(true, 800, false, false);
  w->camera = cameraPath({{.t = 0, .p = {3.0, 1.9, 1.6}, .look = vec3{-1.0, 0.8, -8.0}, .fov = 68, .creep = -0.06}});
  return w;
}

std::shared_ptr<World> flowerEndShot() {
  auto w = farmWorld(true, 200, false, false);
  w->add(bigFlower({0.0, 0.0, -1.1}, 1.5));
  w->tick([=](double t, World& q) { q.fade = clamp((t - 1.35) / 0.45); });
  w->camera = cameraPath({{.t = 0, .p = {0.3, 0.85, 0.25}, .look = vec3{0.0, 0.95, -1.1}, .fov = 60, .creep = 0.1}});
  return w;
}

}  // namespace

RK_SCENE(short_pants) {
  Film f = joinShots({
      {"pants_bang", 1.73, pantsBangShot},
      {"throw_out", 2.25, throwOutShot},
      {"not_alone", 1.56, notAloneShot},
      {"others", 2.81, othersShot},
      {"on_fire", 2.03, onFireShot},
      {"clothesline", 2.91, clotheslineShot},
      {"what_makes", 2.20, whatMakesShot},
      {"sun_eye", 1.80, sunEyeShot},
      {"flower", 2.26, flowerShot},
      {"poison", 2.68, poisonShot},
      {"meadows", 1.19, meadowsShot},
      {"crazy", 1.47, crazyShot},
      {"milk", 1.72, milkShot},
      {"government", 2.96, governmentShot},
      {"spray", 2.26, sprayShot},
      {"spray_wide", 2.57, sprayWideShot},
      {"spray_pants", 3.25, sprayPantsShot},
      {"evaporate", 1.79, evaporateShot},
      {"hidden", 2.92, hiddenShot},
      {"oxygen", 1.89, oxygenShot},
      {"sulfur", 2.74, sulfurShot},
      {"heater", 2.15, heaterShot},
      {"boom", 0.77, boomShot},
      {"run", 1.73, runShot},
      {"learn", 1.92, learnShot},
      {"gone", 1.48, goneShot},
      {"flower_wide", 3.64, flowerWideShot},
      {"flower_end", 1.88, flowerEndShot},
  });
  f.captions = {};
  return f;
}
