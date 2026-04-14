/*
 * hud.cpp — HUD rendering: toolbar, properties, tips, status bar
 */

#include "hud.h"
#include <cstring>

// Colors
static const Color BG_PANEL = {15, 15, 25, 220};
static const Color BG_BUTTON = {30, 30, 45, 255};
static const Color BG_ACTIVE = {245, 158, 11, 255};
static const Color TEXT_WHITE = {241, 245, 249, 255};
static const Color TEXT_MUTED = {148, 163, 184, 255};
static const Color TEXT_AMBER = {245, 158, 11, 255};
static const Color PURPLE_COL = {139, 92, 246, 255};
static const Color CYAN_COL = {6, 182, 212, 255};
static const Color EMERALD = {16, 185, 129, 255};

HUD::HUD() : currentTool(Tool::CAMERA), showHelp(false) {}

void HUD::DrawToolbar() const {
  int sw = GetScreenWidth();

  // Top bar background
  DrawRectangle(0, 0, sw, 50, BG_PANEL);
  DrawRectangle(0, 50, sw, 1, {245, 158, 11, 60});

  // Title
  DrawText("FILM SIMULATOR", 15, 15, 20, TEXT_AMBER);

  // Tool buttons
  struct ToolBtn {
    const char *label;
    const char *icon;
    Tool tool;
    Color col;
  };
  ToolBtn tools[] = {
      {"Camera [1]", "CAM", Tool::CAMERA, TEXT_AMBER},
      {"Light  [2]", "LIT", Tool::LIGHT, PURPLE_COL},
      {"Actor  [3]", "ACT", Tool::ACTOR, CYAN_COL},
      {"Move   [4]", "MOV", Tool::MOVE, EMERALD},
  };

  int bx = 220;
  for (auto &t : tools) {
    bool active = (currentTool == t.tool);
    Color bg = active ? t.col : BG_BUTTON;
    Color fg = active ? Color{10, 10, 20, 255} : TEXT_WHITE;

    DrawRectangleRounded({(float)bx, 8, 100, 34}, 0.3f, 4, bg);
    DrawText(t.label, bx + 10, 16, 14, fg);
    bx += 110;
  }

  // Help toggle
  DrawText("[H] Help", sw - 100, 18, 14, TEXT_MUTED);
}

void HUD::DrawPropertiesPanel(CameraManager &cams, LightingManager &lights,
                              ActorManager &actors) const {
  int sw = GetScreenWidth();
  int sh = GetScreenHeight();
  int pw = 260;
  int px = sw - pw;

  DrawRectangle(px, 55, pw, sh - 55, BG_PANEL);
  DrawRectangle(px, 55, 1, sh - 55, {245, 158, 11, 40});

  int y = 70;
  DrawText("PROPERTIES", px + 15, y, 16, TEXT_AMBER);
  y += 30;

  if (currentTool == Tool::CAMERA) {
    DrawText("Film Cameras", px + 15, y, 14, TEXT_WHITE);
    y += 25;
    for (int i = 0; i < cams.GetCount(); i++) {
      auto &c = cams.cameras[i];
      Color col = c.selected ? TEXT_AMBER : TEXT_MUTED;
      DrawText(
          TextFormat("%d. %s [%dmm]", c.id, c.name.c_str(), (int)c.focalLength),
          px + 20, y, 12, col);
      y += 18;
    }
    y += 10;
    DrawText("[C] Add Camera", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[V] Viewfinder", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[Tab] Cycle Cameras", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[Del] Remove Camera", px + 15, y, 12, TEXT_MUTED);
    y += 20;

    auto *ac = cams.GetActiveCamera();
    if (ac) {
      DrawRectangle(px + 10, y, pw - 20, 1, {100, 100, 120, 60});
      y += 10;
      DrawText("Movement Mode:", px + 15, y, 12, TEXT_WHITE);
      y += 18;

      const char *modes[] = {"Static", "Dolly", "Pan", "Crane", "Tracking"};
      const char *keys[] = {"[F1]", "[F2]", "[F3]", "[F4]", "[F5]"};
      for (int m = 0; m < 5; m++) {
        bool active = ((int)ac->moveMode == m);
        Color mc = active ? TEXT_AMBER : TEXT_MUTED;
        DrawText(TextFormat("%s %s", keys[m], modes[m]), px + 20, y, 12, mc);
        y += 16;
      }

      y += 10;
      DrawText("Focal Length:", px + 15, y, 12, TEXT_WHITE);
      y += 18;
      DrawText(
          TextFormat("  %d mm  (FOV %.0f)", (int)ac->focalLength, ac->GetFOV()),
          px + 15, y, 12, TEXT_AMBER);
      y += 16;
      DrawText("[+/-] Adjust", px + 15, y, 12, TEXT_MUTED);
      y += 20;

      DrawText("[R] Record Take", px + 15, y, 12,
               ac->recording ? RED : TEXT_MUTED);
    }

  } else if (currentTool == Tool::LIGHT) {
    DrawText("Lights", px + 15, y, 14, TEXT_WHITE);
    y += 25;
    for (int i = 0; i < lights.GetCount(); i++) {
      auto &l = lights.lights[i];
      Color col = l.selected ? TEXT_AMBER : TEXT_MUTED;
      const char *state = l.enabled ? "ON" : "OFF";
      DrawText(TextFormat("%d. %s [%s]", l.id, l.name.c_str(), state), px + 20,
               y, 12, col);
      y += 18;
    }
    y += 10;
    DrawText("[L] Add Key Light", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[Tab] Cycle Lights", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[E] Toggle On/Off", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[Del] Remove Light", px + 15, y, 12, TEXT_MUTED);
    y += 20;

    DrawRectangle(px + 10, y, pw - 20, 1, {100, 100, 120, 60});
    y += 10;
    DrawText("Presets:", px + 15, y, 12, TEXT_WHITE);
    y += 18;
    DrawText("[F6] 3-Point", px + 20, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[F7] High Key", px + 20, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[F8] Low Key", px + 20, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[F9] Silhouette", px + 20, y, 12, TEXT_MUTED);
    y += 16;

  } else if (currentTool == Tool::ACTOR) {
    DrawText("Actors", px + 15, y, 14, TEXT_WHITE);
    y += 25;
    for (int i = 0; i < actors.GetCount(); i++) {
      auto &a = actors.actors[i];
      Color col = a.selected ? TEXT_AMBER : TEXT_MUTED;
      DrawText(TextFormat("%d. %s", a.id, a.name.c_str()), px + 20, y, 12, col);
      y += 18;
    }
    y += 10;
    DrawText("[A] Add Actor", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[Tab] Cycle Actors", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[Del] Remove Actor", px + 15, y, 12, TEXT_MUTED);
    y += 20;

    DrawRectangle(px + 10, y, pw - 20, 1, {100, 100, 120, 60});
    y += 10;
    DrawText("Poses:", px + 15, y, 12, TEXT_WHITE);
    y += 18;
    DrawText("[F1] Standing", px + 20, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[F2] Sitting", px + 20, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[F3] Walking", px + 20, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[F4] Arms Out", px + 20, y, 12, TEXT_MUTED);
    y += 16;

  } else if (currentTool == Tool::MOVE) {
    DrawText("Move / Transform", px + 15, y, 14, TEXT_WHITE);
    y += 25;
    DrawText("Click an object to select,", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("then use arrow keys or", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("WASD to move it.", px + 15, y, 12, TEXT_MUTED);
    y += 20;
    DrawText("[Q/E] Rotate Y", px + 15, y, 12, TEXT_MUTED);
    y += 16;
    DrawText("[PgUp/Dn] Move Y", px + 15, y, 12, TEXT_MUTED);
    y += 16;
  }
}

void HUD::DrawStatusBar(Scene &scene, CameraManager &cams,
                        LightingManager &lights, ActorManager &actors) const {
  int sw = GetScreenWidth();
  int sh = GetScreenHeight();

  DrawRectangle(0, sh - 30, sw, 30, BG_PANEL);
  DrawRectangle(0, sh - 30, sw, 1, {245, 158, 11, 40});

  const char *backdrop = "Studio";
  if (scene.GetBackdrop() == Backdrop::OUTDOOR)
    backdrop = "Outdoor";
  if (scene.GetBackdrop() == Backdrop::GREEN_SCREEN)
    backdrop = "Green Screen";

  DrawText(TextFormat("Set: %s  |  Cameras: %d  |  Lights: %d  |  Actors: %d  "
                      "|  Grid: %s  |  FPS: %d",
                      backdrop, cams.GetCount(), lights.GetCount(),
                      actors.GetCount(), scene.IsGridVisible() ? "ON" : "OFF",
                      GetFPS()),
           15, sh - 22, 12, TEXT_MUTED);

  DrawText("[B] Backdrop  [G] Grid", sw - 200, sh - 22, 12, TEXT_MUTED);
}

void HUD::DrawHelp() const {
  if (!showHelp)
    return;

  int sw = GetScreenWidth();
  int sh = GetScreenHeight();
  int w = 500, h = 420;
  int x = (sw - w) / 2, y = (sh - h) / 2;

  DrawRectangle(0, 0, sw, sh, {0, 0, 0, 150});
  DrawRectangleRounded({(float)x, (float)y, (float)w, (float)h}, 0.02f, 4,
                       BG_PANEL);
  DrawRectangleRoundedLines({(float)x, (float)y, (float)w, (float)h}, 0.02f, 4,
                            TEXT_AMBER);

  int ty = y + 20;
  DrawText("FILM SIMULATOR — CONTROLS", x + 20, ty, 18, TEXT_AMBER);
  ty += 35;

  struct HelpLine {
    const char *key;
    const char *desc;
  };
  HelpLine help[] = {
      {"Navigation", ""},
      {"  Mouse Right + Drag", "Orbit camera"},
      {"  Mouse Wheel", "Zoom in/out"},
      {"  W/A/S/D", "Move camera"},
      {"  Shift", "Speed boost"},
      {"", ""},
      {"Tools", ""},
      {"  1 / 2 / 3 / 4", "Camera / Light / Actor / Move tool"},
      {"  C", "Place new camera"},
      {"  L", "Place new light"},
      {"  A", "Place new actor"},
      {"  Tab", "Cycle through objects"},
      {"  V", "Toggle viewfinder mode"},
      {"  R", "Start/stop recording"},
      {"  P", "Playback last take"},
      {"  Del/Backspace", "Remove selected object"},
      {"", ""},
      {"Scene", ""},
      {"  B", "Cycle backdrops"},
      {"  G", "Toggle grid"},
      {"  +/-", "Adjust focal length"},
      {"  F1-F5", "Camera movement modes"},
      {"  F6-F9", "Lighting presets"},
      {"  H", "Toggle this help"},
      {"  Esc", "Exit"},
  };

  for (auto &line : help) {
    if (strlen(line.key) == 0) {
      ty += 5;
    } else if (strlen(line.desc) == 0) {
      DrawText(line.key, x + 25, ty, 14, PURPLE_COL);
      ty += 20;
    } else {
      DrawText(line.key, x + 30, ty, 12, TEXT_WHITE);
      DrawText(line.desc, x + 250, ty, 12, TEXT_MUTED);
      ty += 16;
    }
  }
}

void HUD::DrawTips() const {
  int sh = GetScreenHeight();

  // Subtle tip at bottom-left
  const char *tips[] = {
      "TIP: Use 3-point lighting (F6) as a starting point for any scene",
      "TIP: Wide shots (18mm) show environment; telephoto (200mm) compresses "
      "depth",
      "TIP: Place the camera at eye level for natural perspective",
      "TIP: Low-key lighting creates dramatic, moody atmospheres",
      "TIP: The rule of thirds helps create balanced, dynamic compositions",
  };

  int tipIdx = (GetTime() / 8.0f);
  tipIdx = tipIdx % 5;

  DrawText(tips[tipIdx], 15, sh - 52, 11, {100, 120, 160, 150});
}

Tool HUD::HandleToolbarInput() {
  if (IsKeyPressed(KEY_ONE))
    currentTool = Tool::CAMERA;
  if (IsKeyPressed(KEY_TWO))
    currentTool = Tool::LIGHT;
  if (IsKeyPressed(KEY_THREE))
    currentTool = Tool::ACTOR;
  if (IsKeyPressed(KEY_FOUR))
    currentTool = Tool::MOVE;
  if (IsKeyPressed(KEY_H))
    showHelp = !showHelp;
  return currentTool;
}
