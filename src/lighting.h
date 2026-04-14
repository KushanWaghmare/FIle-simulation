/*
 * lighting.h — Light placement, properties, presets
 */

#pragma once
#include "raylib.h"
#include <string>
#include <vector>

enum class LightType {
  KEY,
  FILL,
  BACK,
  PRACTICAL,
};

struct FilmLight {
  int id;
  std::string name;
  LightType type;
  Vector3 position;
  Vector3 target;
  Color lightColor;
  float intensity; // 0.0 - 1.0
  float coneAngle; // degrees (for spot)
  bool enabled;
  bool selected;

  FilmLight(int id, LightType type, Vector3 pos, Vector3 tgt, Color col);

  void Draw() const;
  void DrawGizmo() const;
};

class LightingManager {
public:
  std::vector<FilmLight> lights;
  int activeLightIdx;

  LightingManager();

  FilmLight &AddLight(LightType type, Vector3 pos, Vector3 target);
  void RemoveLight(int idx);
  void SelectLight(int idx);
  FilmLight *GetActiveLight();

  // Presets
  void ApplyThreePoint();
  void ApplyHighKey();
  void ApplyLowKey();
  void ApplySilhouette();

  void DrawAll() const;
  int GetCount() const { return (int)lights.size(); }
};
