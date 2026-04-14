/*
 * recorder.cpp — Playback of recorded camera takes
 */

#include "recorder.h"

Recorder::Recorder() : isPlaying(false), playbackFrame(0), totalFrames(0) {}

void Recorder::StartPlayback(FilmCamera *cam) {
  if (!cam || cam->recordedPath.empty())
    return;

  isPlaying = true;
  playbackFrame = 0;
  totalFrames = (int)cam->recordedPath.size();
}

void Recorder::UpdatePlayback(FilmCamera *cam, float dt) {
  if (!isPlaying || !cam || cam->recordedPath.empty())
    return;

  if (playbackFrame < totalFrames) {
    auto &kf = cam->recordedPath[playbackFrame];
    cam->position = kf.position;
    cam->target = kf.target;
    playbackFrame++;
  } else {
    StopPlayback();
  }
}

void Recorder::StopPlayback() {
  isPlaying = false;
  playbackFrame = 0;
}

void Recorder::DrawPlaybackUI() const {
  if (!isPlaying)
    return;

  int sw = GetScreenWidth();
  int sh = GetScreenHeight();

  // Timeline bar
  float progress =
      (totalFrames > 0) ? (float)playbackFrame / (float)totalFrames : 0.0f;

  int barY = sh - 60;
  int barW = sw - 300;
  int barH = 6;
  int barX = 15;

  DrawRectangle(barX, barY, barW, barH, {30, 30, 45, 200});
  DrawRectangle(barX, barY, (int)(barW * progress), barH, {245, 158, 11, 255});

  // Playback indicator
  DrawText(TextFormat("▶ PLAYBACK  %d / %d", playbackFrame, totalFrames), barX,
           barY - 18, 12, {245, 158, 11, 200});

  // Frame border effect
  DrawRectangleLinesEx({2, 2, (float)(sw - 4), (float)(sh - 4)}, 2,
                       {245, 158, 11, 100});
}
