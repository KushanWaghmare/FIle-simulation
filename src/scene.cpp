/*
 * scene.cpp — Scene rendering: studio, outdoor, green screen
 */

#include "scene.h"

// ── Scene ────────────────────────────────────────────────────────

Scene::Scene() : currentBackdrop(Backdrop::STUDIO), showGrid(true) {}

void Scene::SetBackdrop(Backdrop bd) { currentBackdrop = bd; }

void Scene::ToggleGrid() { showGrid = !showGrid; }

void Scene::DrawScene() const {
  switch (currentBackdrop) {
  case Backdrop::STUDIO:
    DrawStudio();
    break;
  case Backdrop::OUTDOOR:
    DrawOutdoor();
    break;
  case Backdrop::GREEN_SCREEN:
    DrawGreenScreen();
    break;
  }
  if (showGrid)
    DrawGrid();
}

void Scene::DrawGrid() const { ::DrawGrid(40, 1.0f); }

// ── Studio Set ───────────────────────────────────────────────────

void Scene::DrawStudio() const {
  // Floor
  DrawPlane({0, 0, 0}, {40, 40}, {30, 30, 35, 255});

  // Back wall
  DrawCube({0, 7.5f, 20}, 40, 15, 0.3f, {25, 25, 30, 255});
  DrawCubeWires({0, 7.5f, 20}, 40, 15, 0.3f, {40, 40, 50, 255});

  // Left wall
  DrawCube({-20, 7.5f, 0}, 0.3f, 15, 40, {28, 28, 33, 255});
  DrawCubeWires({-20, 7.5f, 0}, 0.3f, 15, 40, {40, 40, 50, 255});

  // Right wall
  DrawCube({20, 7.5f, 0}, 0.3f, 15, 40, {28, 28, 33, 255});
  DrawCubeWires({20, 7.5f, 0}, 0.3f, 15, 40, {40, 40, 50, 255});

  // Props
  DrawTable({0, 0, 2});
  DrawChair({-1.5f, 0, 0});
  DrawChair({1.5f, 0, 0});
}

void Scene::DrawOutdoor() const {
  // Ground
  DrawPlane({0, 0, 0}, {60, 60}, {40, 80, 30, 255});

  // Trees
  Vector3 treePositions[] = {
      {-8, 0, 10}, {10, 0, 12}, {-12, 0, 5}, {6, 0, -8}, {-5, 0, -10}};
  for (auto &tp : treePositions) {
    // Trunk
    DrawCube({tp.x, 1.5f, tp.z}, 0.4f, 3.0f, 0.4f, {80, 50, 30, 255});
    // Canopy
    DrawCylinder({tp.x, 4.5f, tp.z}, 0, 2.0f, 3.0f, 8, {30, 100, 30, 255});
  }
}

void Scene::DrawGreenScreen() const {
  DrawPlane({0, 0, 0}, {40, 40}, {30, 30, 35, 255});

  // Green screen backdrop
  DrawCube({0, 7.5f, 12}, 20, 15, 0.2f, {0, 177, 64, 255});

  // Side returns (curved would be ideal, using angled panels)
  DrawCube({-10, 7.5f, 7}, 0.2f, 15, 10, {0, 160, 58, 255});
  DrawCube({10, 7.5f, 7}, 0.2f, 15, 10, {0, 160, 58, 255});

  // Green floor mat
  DrawPlane({0, 0.01f, 7}, {20, 10}, {0, 150, 50, 255});
}

void Scene::DrawTable(Vector3 pos) const {
  // Tabletop
  DrawCube({pos.x, pos.y + 1.0f, pos.z}, 3.0f, 0.1f, 1.5f, {80, 50, 30, 255});
  DrawCubeWires({pos.x, pos.y + 1.0f, pos.z}, 3.0f, 0.1f, 1.5f,
                {100, 65, 40, 255});

  // Legs
  float legX[] = {-1.2f, 1.2f, -1.2f, 1.2f};
  float legZ[] = {-0.5f, -0.5f, 0.5f, 0.5f};
  for (int i = 0; i < 4; i++) {
    DrawCube({pos.x + legX[i], pos.y + 0.5f, pos.z + legZ[i]}, 0.1f, 1.0f, 0.1f,
             {70, 45, 25, 255});
  }
}

void Scene::DrawChair(Vector3 pos) const {
  // Seat
  DrawCube({pos.x, pos.y + 0.7f, pos.z}, 0.8f, 0.08f, 0.8f, {60, 60, 70, 255});
  // Back
  DrawCube({pos.x, pos.y + 1.1f, pos.z - 0.36f}, 0.8f, 0.8f, 0.08f,
           {55, 55, 65, 255});
  // Legs
  float lx[] = {-0.3f, 0.3f, -0.3f, 0.3f};
  float lz[] = {-0.3f, -0.3f, 0.3f, 0.3f};
  for (int i = 0; i < 4; i++) {
    DrawCube({pos.x + lx[i], pos.y + 0.35f, pos.z + lz[i]}, 0.06f, 0.7f, 0.06f,
             {50, 50, 55, 255});
  }
}
