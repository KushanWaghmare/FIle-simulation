/*
 * film_camera.cpp — Film camera rendering, movement, and recording
 */

#include "film_camera.h"
#include <cmath>

// ── FilmCamera ───────────────────────────────────────────────────

FilmCamera::FilmCamera(int id, Vector3 pos, Vector3 tgt)
    : id(id), position(pos), target(tgt), focalLength(35.0f),
      moveMode(CameraMove::STATIC), selected(false), recording(false),
      dollySpeed(2.0f), panSpeed(15.0f), craneSpeed(1.5f), animTime(0),
      initialPos(pos), initialTarget(tgt) {
  name = "Camera " + std::to_string(id);
}

float FilmCamera::GetFOV() const {
  // 35mm sensor: FOV = 2 * atan(18 / focal_length)
  return 2.0f * RAD2DEG * atanf(18.0f / focalLength);
}

Camera3D FilmCamera::GetRaylibCamera() const {
  Camera3D cam = {};
  cam.position = position;
  cam.target = target;
  cam.up = {0, 1, 0};
  cam.fovy = GetFOV();
  cam.projection = CAMERA_PERSPECTIVE;
  return cam;
}

void FilmCamera::SetFocalLength(float mm) {
  focalLength = Clamp(mm, 12.0f, 200.0f);
}

void FilmCamera::StartRecording() {
  recordedPath.clear();
  recording = true;
  animTime = 0;
}

void FilmCamera::StopRecording() { recording = false; }

void FilmCamera::Update(float dt) {
  animTime += dt;

  Vector3 forward = Vector3Normalize(Vector3Subtract(target, position));
  Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, {0, 1, 0}));

  switch (moveMode) {
  case CameraMove::DOLLY: {
    float move = sinf(animTime * 0.5f) * dollySpeed * dt * 30.0f;
    position = Vector3Add(position, Vector3Scale(forward, move * dt * 2));
    target = Vector3Add(target, Vector3Scale(forward, move * dt * 2));
    break;
  }
  case CameraMove::PAN: {
    float angle = panSpeed * dt;
    // Rotate target around position on Y axis
    Vector3 diff = Vector3Subtract(target, position);
    float cosA = cosf(angle * DEG2RAD);
    float sinA = sinf(angle * DEG2RAD);
    target.x = position.x + diff.x * cosA + diff.z * sinA;
    target.z = position.z - diff.x * sinA + diff.z * cosA;
    break;
  }
  case CameraMove::CRANE: {
    float lift = sinf(animTime * 0.3f) * craneSpeed * dt * 10.0f;
    position.y += lift * dt;
    position.y = Clamp(position.y, 0.5f, 15.0f);
    // Look down as we go up
    target.y = position.y - (position.y * 0.3f);
    break;
  }
  case CameraMove::TRACKING:
    // Target is updated externally
    break;
  case CameraMove::STATIC:
  default:
    break;
  }

  // Record keyframe
  if (recording) {
    CameraKeyframe kf;
    kf.position = position;
    kf.target = target;
    kf.timestamp = animTime;
    recordedPath.push_back(kf);
  }
}

void FilmCamera::Draw() const { DrawCameraBody(); }

void FilmCamera::DrawCameraBody() const {
  Color bodyColor = selected ? Color{80, 80, 100, 255} : Color{50, 50, 60, 255};
  Color accentColor =
      selected ? Color{255, 200, 50, 255} : Color{245, 158, 11, 255};

  // Camera body
  DrawCube(position, 0.6f, 0.4f, 0.8f, bodyColor);
  DrawCubeWires(position, 0.6f, 0.4f, 0.8f, accentColor);

  // Lens direction indicator
  Vector3 forward = Vector3Normalize(Vector3Subtract(target, position));
  Vector3 lensPos = Vector3Add(position, Vector3Scale(forward, 0.5f));
  DrawCube(lensPos, 0.25f, 0.25f, 0.3f, {30, 30, 40, 255});

  // Lens ring
  Vector3 ringPos = Vector3Add(position, Vector3Scale(forward, 0.7f));
  DrawCube(ringPos, 0.3f, 0.3f, 0.05f, accentColor);

  // Viewfinder bump
  DrawCube({position.x, position.y + 0.3f, position.z}, 0.15f, 0.2f, 0.15f,
           {40, 40, 50, 255});

  // Tripod legs (simplified as lines)
  Color tripodColor = {60, 60, 60, 255};
  Vector3 legBase1 = {position.x - 0.5f, 0, position.z - 0.5f};
  Vector3 legBase2 = {position.x + 0.5f, 0, position.z - 0.5f};
  Vector3 legBase3 = {position.x, 0, position.z + 0.5f};
  DrawLine3D(position, legBase1, tripodColor);
  DrawLine3D(position, legBase2, tripodColor);
  DrawLine3D(position, legBase3, tripodColor);

  // Direction line (where camera points)
  Vector3 dirEnd = Vector3Add(position, Vector3Scale(forward, 2.0f));
  DrawLine3D(ringPos, dirEnd,
             {accentColor.r, accentColor.g, accentColor.b, 100});
}

void FilmCamera::DrawViewfinder() const {
  // Draw rule-of-thirds overlay
  int sw = GetScreenWidth();
  int sh = GetScreenHeight();

  Color lineColor = {245, 158, 11, 60};
  // Vertical thirds
  DrawLine(sw / 3, 0, sw / 3, sh, lineColor);
  DrawLine(2 * sw / 3, 0, 2 * sw / 3, sh, lineColor);
  // Horizontal thirds
  DrawLine(0, sh / 3, sw, sh / 3, lineColor);
  DrawLine(0, 2 * sh / 3, sw, 2 * sh / 3, lineColor);

  // Viewfinder border
  DrawRectangleLinesEx({0, 0, (float)sw, (float)sh}, 3, {245, 158, 11, 180});

  // Camera info
  DrawRectangle(10, sh - 50, 300, 40, {0, 0, 0, 180});
  DrawText(TextFormat("CAM %d | %dmm | FOV %.0f° | %s", id, (int)focalLength,
                      GetFOV(), name.c_str()),
           20, sh - 42, 16, {245, 158, 11, 255});

  // REC indicator
  if (recording) {
    DrawCircle(sw - 30, 30, 8, RED);
    DrawText("REC", sw - 60, 22, 16, RED);
  }
}

// ── CameraManager ────────────────────────────────────────────────

CameraManager::CameraManager() : activeCameraIdx(-1), viewfinderMode(false) {}

FilmCamera &CameraManager::AddCamera(Vector3 pos, Vector3 target) {
  int id = (int)cameras.size() + 1;
  cameras.emplace_back(id, pos, target);
  return cameras.back();
}

void CameraManager::RemoveCamera(int idx) {
  if (idx >= 0 && idx < (int)cameras.size()) {
    cameras.erase(cameras.begin() + idx);
    if (activeCameraIdx >= (int)cameras.size()) {
      activeCameraIdx = cameras.empty() ? -1 : (int)cameras.size() - 1;
    }
  }
}

void CameraManager::SelectCamera(int idx) {
  for (auto &c : cameras)
    c.selected = false;
  if (idx >= 0 && idx < (int)cameras.size()) {
    activeCameraIdx = idx;
    cameras[idx].selected = true;
  }
}

FilmCamera *CameraManager::GetActiveCamera() {
  if (activeCameraIdx >= 0 && activeCameraIdx < (int)cameras.size())
    return &cameras[activeCameraIdx];
  return nullptr;
}

void CameraManager::EnterViewfinder() {
  if (activeCameraIdx >= 0)
    viewfinderMode = true;
}

void CameraManager::ExitViewfinder() { viewfinderMode = false; }

void CameraManager::Update(float dt) {
  for (auto &c : cameras) {
    if (c.moveMode != CameraMove::STATIC) {
      c.Update(dt);
    }
  }
}

void CameraManager::DrawAll() const {
  for (const auto &c : cameras) {
    c.Draw();
  }
}
