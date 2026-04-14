/*
 * film_camera.h — Film camera system: placement, viewfinder, movements
 */

#pragma once
#include "raylib.h"
#include "raymath.h"
#include <string>
#include <vector>

// ── Camera movement modes ────────────────────────────────────────
enum class CameraMove {
  STATIC,
  DOLLY,    // forward/backward on track
  PAN,      // horizontal rotation
  CRANE,    // vertical sweep
  TRACKING, // follow a target
};

// ── Keyframe for recorded path ───────────────────────────────────
struct CameraKeyframe {
  Vector3 position;
  Vector3 target;
  float timestamp;
};

// ── A single film camera placed in the scene ─────────────────────
class FilmCamera {
public:
  int id;
  std::string name;
  Vector3 position;
  Vector3 target;
  float focalLength; // mm (18-200)
  CameraMove moveMode;
  bool selected;
  bool recording;

  // Movement speeds
  float dollySpeed;
  float panSpeed;
  float craneSpeed;

  // Recorded path
  std::vector<CameraKeyframe> recordedPath;

  FilmCamera(int id, Vector3 pos, Vector3 tgt);

  void Draw() const;
  void DrawViewfinder() const;
  void Update(float dt);
  float GetFOV() const;
  Camera3D GetRaylibCamera() const;

  void StartRecording();
  void StopRecording();

  void SetFocalLength(float mm);

private:
  float animTime;
  Vector3 initialPos;
  Vector3 initialTarget;

  void DrawCameraBody() const;
};

// ── Camera manager ───────────────────────────────────────────────
class CameraManager {
public:
  std::vector<FilmCamera> cameras;
  int activeCameraIdx;
  bool viewfinderMode;

  CameraManager();

  FilmCamera &AddCamera(Vector3 pos, Vector3 target);
  void RemoveCamera(int idx);
  void SelectCamera(int idx);
  FilmCamera *GetActiveCamera();

  void EnterViewfinder();
  void ExitViewfinder();

  void Update(float dt);
  void DrawAll() const;

  int GetCount() const { return (int)cameras.size(); }
};
