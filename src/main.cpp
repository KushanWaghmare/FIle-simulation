/*
 * Film Simulator — main.cpp
 * Entry point: 3D film simulation with cameras, lighting, actors
 */

#include "actors.h"
#include "film_camera.h"
#include "hud.h"
#include "lighting.h"
#include "raylib.h"
#include "raymath.h"
#include "recorder.h"
#include "scene.h"

// ── Free-orbit camera ────────────────────────────────────────────
struct OrbitCamera {
  Camera3D cam;
  float distance;
  float yaw;
  float pitch;
  Vector3 target;

  void Init() {
    distance = 15.0f;
    yaw = -45.0f;
    pitch = 30.0f;
    target = {0, 1, 0};
    Update();
  }

  void Update() {
    float radYaw = yaw * DEG2RAD;
    float radPitch = pitch * DEG2RAD;
    cam.position = {
        target.x + distance * cosf(radPitch) * sinf(radYaw),
        target.y + distance * sinf(radPitch),
        target.z + distance * cosf(radPitch) * cosf(radYaw),
    };
    cam.target = target;
    cam.up = {0, 1, 0};
    cam.fovy = 60.0f;
    cam.projection = CAMERA_PERSPECTIVE;
  }

  void HandleInput(float dt) {
    float speed = IsKeyDown(KEY_LEFT_SHIFT) ? 20.0f : 8.0f;

    // Orbit (right mouse drag)
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
      Vector2 delta = GetMouseDelta();
      yaw -= delta.x * 0.3f;
      pitch += delta.y * 0.3f;
      pitch = Clamp(pitch, -85.0f, 85.0f);
    }

    // Zoom (scroll)
    float wheel = GetMouseWheelMove();
    distance -= wheel * 2.0f;
    distance = Clamp(distance, 2.0f, 60.0f);

    // WASD movement
    Vector3 forward =
        Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    forward.y = 0;
    forward = Vector3Normalize(forward);
    Vector3 right = Vector3CrossProduct(forward, {0, 1, 0});

    if (IsKeyDown(KEY_W))
      target = Vector3Add(target, Vector3Scale(forward, speed * dt));
    if (IsKeyDown(KEY_S))
      target = Vector3Subtract(target, Vector3Scale(forward, speed * dt));
    if (IsKeyDown(KEY_A))
      target = Vector3Subtract(target, Vector3Scale(right, speed * dt));
    if (IsKeyDown(KEY_D))
      target = Vector3Add(target, Vector3Scale(right, speed * dt));

    Update();
  }
};

// ── Main ─────────────────────────────────────────────────────────

int main() {
  // Window
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 820, "Film Simulator — 3D Filmmaking Tool");
  SetTargetFPS(60);

  // Orbit camera
  OrbitCamera orbit;
  orbit.Init();

  // Scene
  Scene scene;

  // Managers
  CameraManager camMgr;
  LightingManager lightMgr;
  ActorManager actorMgr;
  Recorder recorder;
  HUD hud;

  // Place some defaults
  camMgr.AddCamera({0, 2, -6}, {0, 1, 2});
  lightMgr.ApplyThreePoint();
  actorMgr.AddActor({0, 0, 2});

  int backdropIdx = 0;
  const Backdrop backdrops[] = {Backdrop::STUDIO, Backdrop::OUTDOOR,
                                Backdrop::GREEN_SCREEN};
  int numBackdrops = 3;

  // ── Main Loop ────────────────────────────────────────────
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    // ── Input ────────────────────────────────────────────
    hud.HandleToolbarInput();

    // Don't process scene inputs if help is open
    if (hud.showHelp) {
      BeginDrawing();
      ClearBackground({10, 14, 26, 255});
      BeginMode3D(orbit.cam);
      scene.DrawScene();
      camMgr.DrawAll();
      lightMgr.DrawAll();
      actorMgr.DrawAll();
      EndMode3D();
      hud.DrawToolbar();
      hud.DrawPropertiesPanel(camMgr, lightMgr, actorMgr);
      hud.DrawStatusBar(scene, camMgr, lightMgr, actorMgr);
      hud.DrawTips();
      hud.DrawHelp();
      EndDrawing();
      continue;
    }

    // Camera navigation (only when not in viewfinder)
    if (!camMgr.viewfinderMode && !recorder.isPlaying) {
      orbit.HandleInput(dt);
    }

    // Backdrop cycling
    if (IsKeyPressed(KEY_B)) {
      backdropIdx = (backdropIdx + 1) % numBackdrops;
      scene.SetBackdrop(backdrops[backdropIdx]);
    }

    // Grid toggle
    if (IsKeyPressed(KEY_G)) {
      scene.ToggleGrid();
    }

    // ── Tool-specific input ──────────────────────────────

    if (hud.currentTool == Tool::CAMERA) {
      // Add camera
      if (IsKeyPressed(KEY_C)) {
        Vector3 pos = orbit.target;
        pos.y = 2.0f;
        camMgr.AddCamera(pos, Vector3Add(pos, {0, 0, 5}));
      }

      // Cycle cameras
      if (IsKeyPressed(KEY_TAB) && camMgr.GetCount() > 0) {
        int next = (camMgr.activeCameraIdx + 1) % camMgr.GetCount();
        camMgr.SelectCamera(next);
      }

      // Viewfinder toggle
      if (IsKeyPressed(KEY_V)) {
        if (camMgr.viewfinderMode)
          camMgr.ExitViewfinder();
        else
          camMgr.EnterViewfinder();
      }

      // Movement modes
      FilmCamera *ac = camMgr.GetActiveCamera();
      if (ac) {
        if (IsKeyPressed(KEY_F1))
          ac->moveMode = CameraMove::STATIC;
        if (IsKeyPressed(KEY_F2))
          ac->moveMode = CameraMove::DOLLY;
        if (IsKeyPressed(KEY_F3))
          ac->moveMode = CameraMove::PAN;
        if (IsKeyPressed(KEY_F4))
          ac->moveMode = CameraMove::CRANE;
        if (IsKeyPressed(KEY_F5))
          ac->moveMode = CameraMove::TRACKING;

        // Focal length
        if (IsKeyDown(KEY_EQUAL) || IsKeyDown(KEY_KP_ADD))
          ac->SetFocalLength(ac->focalLength + 1);
        if (IsKeyDown(KEY_MINUS) || IsKeyDown(KEY_KP_SUBTRACT))
          ac->SetFocalLength(ac->focalLength - 1);

        // Record
        if (IsKeyPressed(KEY_R)) {
          if (ac->recording)
            ac->StopRecording();
          else
            ac->StartRecording();
        }

        // Playback
        if (IsKeyPressed(KEY_P)) {
          if (recorder.isPlaying) {
            recorder.StopPlayback();
            camMgr.ExitViewfinder();
          } else {
            recorder.StartPlayback(ac);
            camMgr.EnterViewfinder();
          }
        }
      }

      // Delete camera
      if (IsKeyPressed(KEY_DELETE) || IsKeyPressed(KEY_BACKSPACE)) {
        if (camMgr.activeCameraIdx >= 0)
          camMgr.RemoveCamera(camMgr.activeCameraIdx);
      }

    } else if (hud.currentTool == Tool::LIGHT) {
      // Add light
      if (IsKeyPressed(KEY_L)) {
        Vector3 pos = orbit.target;
        pos.y = 5.0f;
        lightMgr.AddLight(LightType::KEY, pos, {0, 1, 0});
      }

      // Cycle lights
      if (IsKeyPressed(KEY_TAB) && lightMgr.GetCount() > 0) {
        int next = (lightMgr.activeLightIdx + 1) % lightMgr.GetCount();
        lightMgr.SelectLight(next);
      }

      // Toggle
      if (IsKeyPressed(KEY_E)) {
        FilmLight *l = lightMgr.GetActiveLight();
        if (l)
          l->enabled = !l->enabled;
      }

      // Presets
      if (IsKeyPressed(KEY_F6))
        lightMgr.ApplyThreePoint();
      if (IsKeyPressed(KEY_F7))
        lightMgr.ApplyHighKey();
      if (IsKeyPressed(KEY_F8))
        lightMgr.ApplyLowKey();
      if (IsKeyPressed(KEY_F9))
        lightMgr.ApplySilhouette();

      // Delete
      if (IsKeyPressed(KEY_DELETE) || IsKeyPressed(KEY_BACKSPACE)) {
        if (lightMgr.activeLightIdx >= 0)
          lightMgr.RemoveLight(lightMgr.activeLightIdx);
      }

    } else if (hud.currentTool == Tool::ACTOR) {
      // Add actor
      if (IsKeyPressed(KEY_A)) {
        Vector3 pos = orbit.target;
        pos.y = 0;
        actorMgr.AddActor(pos);
      }

      // Cycle actors
      if (IsKeyPressed(KEY_TAB) && actorMgr.GetCount() > 0) {
        int next = (actorMgr.activeActorIdx + 1) % actorMgr.GetCount();
        actorMgr.SelectActor(next);
      }

      // Poses
      Actor *aa = actorMgr.GetActiveActor();
      if (aa) {
        if (IsKeyPressed(KEY_F1))
          aa->SetPose(ActorPose::STANDING);
        if (IsKeyPressed(KEY_F2))
          aa->SetPose(ActorPose::SITTING);
        if (IsKeyPressed(KEY_F3))
          aa->SetPose(ActorPose::WALKING);
        if (IsKeyPressed(KEY_F4))
          aa->SetPose(ActorPose::ARMS_OUT);
      }

      // Delete
      if (IsKeyPressed(KEY_DELETE) || IsKeyPressed(KEY_BACKSPACE)) {
        if (actorMgr.activeActorIdx >= 0)
          actorMgr.RemoveActor(actorMgr.activeActorIdx);
      }

    } else if (hud.currentTool == Tool::MOVE) {
      // Move selected objects with arrow keys
      float moveSpeed = 3.0f * dt;
      Vector3 mv = {0, 0, 0};
      if (IsKeyDown(KEY_UP))
        mv.z += moveSpeed;
      if (IsKeyDown(KEY_DOWN))
        mv.z -= moveSpeed;
      if (IsKeyDown(KEY_LEFT))
        mv.x -= moveSpeed;
      if (IsKeyDown(KEY_RIGHT))
        mv.x += moveSpeed;
      if (IsKeyDown(KEY_PAGE_UP))
        mv.y += moveSpeed;
      if (IsKeyDown(KEY_PAGE_DOWN))
        mv.y -= moveSpeed;

      FilmCamera *mc = camMgr.GetActiveCamera();
      if (mc && mc->selected) {
        mc->position = Vector3Add(mc->position, mv);
        mc->target = Vector3Add(mc->target, mv);
        if (IsKeyDown(KEY_Q))
          mc->target.x -= moveSpeed;
        if (IsKeyDown(KEY_E))
          mc->target.x += moveSpeed;
      }
      FilmLight *ml = lightMgr.GetActiveLight();
      if (ml && ml->selected) {
        ml->position = Vector3Add(ml->position, mv);
      }
      Actor *ma = actorMgr.GetActiveActor();
      if (ma && ma->selected) {
        ma->position = Vector3Add(ma->position, mv);
        if (IsKeyDown(KEY_Q))
          ma->rotationY -= 45.0f * dt;
        if (IsKeyDown(KEY_E))
          ma->rotationY += 45.0f * dt;
      }
    }

    // ── Update ───────────────────────────────────────────
    camMgr.Update(dt);
    if (recorder.isPlaying)
      recorder.UpdatePlayback(camMgr.GetActiveCamera(), dt);

    // ── Draw ─────────────────────────────────────────────
    BeginDrawing();
    ClearBackground({10, 14, 26, 255});

    // Pick which camera to render from
    Camera3D renderCam = orbit.cam;
    if (camMgr.viewfinderMode || recorder.isPlaying) {
      FilmCamera *vc = camMgr.GetActiveCamera();
      if (vc)
        renderCam = vc->GetRaylibCamera();
    }

    BeginMode3D(renderCam);
    scene.DrawScene();
    camMgr.DrawAll();
    lightMgr.DrawAll();
    actorMgr.DrawAll();
    EndMode3D();

    // HUD (2D overlays)
    hud.DrawToolbar();
    hud.DrawPropertiesPanel(camMgr, lightMgr, actorMgr);
    hud.DrawStatusBar(scene, camMgr, lightMgr, actorMgr);
    hud.DrawTips();

    // Viewfinder overlay
    if (camMgr.viewfinderMode) {
      FilmCamera *vc = camMgr.GetActiveCamera();
      if (vc)
        vc->DrawViewfinder();
    }

    // Playback overlay
    recorder.DrawPlaybackUI();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
