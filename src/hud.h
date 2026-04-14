/*
 * hud.h — On-screen HUD: toolbar, properties panel, tips
 */

#pragma once
#include "actors.h"
#include "film_camera.h"
#include "lighting.h"
#include "raylib.h"
#include "scene.h"

enum class Tool {
  CAMERA,
  LIGHT,
  ACTOR,
  MOVE,
};

class HUD {
public:
  Tool currentTool;
  bool showHelp;

  HUD();

  void DrawToolbar() const;
  void DrawPropertiesPanel(CameraManager &cams, LightingManager &lights,
                           ActorManager &actors) const;
  void DrawStatusBar(Scene &scene, CameraManager &cams, LightingManager &lights,
                     ActorManager &actors) const;
  void DrawHelp() const;
  void DrawTips() const;

  Tool HandleToolbarInput();
};
