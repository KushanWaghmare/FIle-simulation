/*
 * lighting.cpp — Film lights rendering and presets
 */

#include "lighting.h"
#include "raymath.h"
#include <cmath>

static const char *LightTypeName(LightType t) {
  switch (t) {
  case LightType::KEY:
    return "Key";
  case LightType::FILL:
    return "Fill";
  case LightType::BACK:
    return "Back";
  case LightType::PRACTICAL:
    return "Practical";
  }
  return "Light";
}

// ── FilmLight ────────────────────────────────────────────────────

FilmLight::FilmLight(int id, LightType type, Vector3 pos, Vector3 tgt,
                     Color col)
    : id(id), type(type), position(pos), target(tgt), lightColor(col),
      intensity(1.0f), coneAngle(45.0f), enabled(true), selected(false) {
  name = std::string(LightTypeName(type)) + " " + std::to_string(id);
}

void FilmLight::Draw() const {
  if (!enabled)
    return;

  Color drawColor = selected
                        ? Color{255, 255, 100, 255}
                        : Color{lightColor.r, lightColor.g, lightColor.b, 200};

  // Light body (small sphere)
  DrawSphere(position, 0.2f, drawColor);

  // Direction indicator
  Vector3 dir = Vector3Normalize(Vector3Subtract(target, position));
  Vector3 endPos = Vector3Add(position, Vector3Scale(dir, 1.5f));
  DrawLine3D(position, endPos, drawColor);

  // Cone visualization (simplified)
  float coneRad = tanf(coneAngle * DEG2RAD * 0.5f) * 1.5f;
  DrawCircle3D(endPos, coneRad, {1, 0, 0}, 90.0f,
               {drawColor.r, drawColor.g, drawColor.b, 60});

  // Light beam (faint lines)
  Color beamColor = {lightColor.r, lightColor.g, lightColor.b,
                     (unsigned char)(40 * intensity)};
  for (int i = 0; i < 8; i++) {
    float angle = (float)i * 45.0f * DEG2RAD;
    Vector3 beamEnd = {endPos.x + coneRad * cosf(angle),
                       endPos.y + coneRad * sinf(angle), endPos.z};
    DrawLine3D(position, beamEnd, beamColor);
  }

  // Ground projection (light pool)
  if (position.y > 0.5f) {
    float groundRadius = (position.y / 2.0f) * tanf(coneAngle * DEG2RAD * 0.5f);
    DrawCircle3D({target.x, 0.02f, target.z}, groundRadius, {1, 0, 0}, 90.0f,
                 {lightColor.r, lightColor.g, lightColor.b,
                  (unsigned char)(30 * intensity)});
  }
}

void FilmLight::DrawGizmo() const {
  Color col = enabled ? lightColor : GRAY;
  DrawSphereWires(position, 0.3f, 6, 6, col);
}

// ── LightingManager ──────────────────────────────────────────────

LightingManager::LightingManager() : activeLightIdx(-1) {}

FilmLight &LightingManager::AddLight(LightType type, Vector3 pos,
                                     Vector3 target) {
  int id = (int)lights.size() + 1;
  Color col;
  switch (type) {
  case LightType::KEY:
    col = {255, 240, 200, 255};
    break;
  case LightType::FILL:
    col = {180, 200, 255, 255};
    break;
  case LightType::BACK:
    col = {200, 180, 255, 255};
    break;
  case LightType::PRACTICAL:
    col = {255, 200, 150, 255};
    break;
  }
  lights.emplace_back(id, type, pos, target, col);
  return lights.back();
}

void LightingManager::RemoveLight(int idx) {
  if (idx >= 0 && idx < (int)lights.size()) {
    lights.erase(lights.begin() + idx);
    if (activeLightIdx >= (int)lights.size())
      activeLightIdx = lights.empty() ? -1 : (int)lights.size() - 1;
  }
}

void LightingManager::SelectLight(int idx) {
  for (auto &l : lights)
    l.selected = false;
  if (idx >= 0 && idx < (int)lights.size()) {
    activeLightIdx = idx;
    lights[idx].selected = true;
  }
}

FilmLight *LightingManager::GetActiveLight() {
  if (activeLightIdx >= 0 && activeLightIdx < (int)lights.size())
    return &lights[activeLightIdx];
  return nullptr;
}

void LightingManager::ApplyThreePoint() {
  lights.clear();
  AddLight(LightType::KEY, {-5, 6, -3}, {0, 1, 0});
  AddLight(LightType::FILL, {4, 4, -2}, {0, 1, 0});
  AddLight(LightType::BACK, {0, 5, 5}, {0, 1, 0});
}

void LightingManager::ApplyHighKey() {
  lights.clear();
  auto &key = AddLight(LightType::KEY, {-4, 7, -3}, {0, 1, 0});
  key.intensity = 1.0f;
  auto &fill = AddLight(LightType::FILL, {4, 6, -2}, {0, 1, 0});
  fill.intensity = 0.8f;
  auto &back = AddLight(LightType::BACK, {0, 5, 5}, {0, 1, 0});
  back.intensity = 0.6f;
  AddLight(LightType::PRACTICAL, {-6, 5, 0}, {0, 1, 0});
}

void LightingManager::ApplyLowKey() {
  lights.clear();
  auto &key = AddLight(LightType::KEY, {-5, 5, -4}, {0, 1, 0});
  key.intensity = 0.7f;
  key.coneAngle = 30.0f;
}

void LightingManager::ApplySilhouette() {
  lights.clear();
  auto &back = AddLight(LightType::BACK, {0, 4, 6}, {0, 1, 0});
  back.intensity = 1.0f;
}

void LightingManager::DrawAll() const {
  for (const auto &l : lights) {
    l.Draw();
  }
}
