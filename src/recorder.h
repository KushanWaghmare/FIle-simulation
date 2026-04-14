/*
 * recorder.h — Take recording and playback
 */

#pragma once
#include "film_camera.h"
#include "raylib.h"

class Recorder {
public:
  bool isPlaying;
  int playbackFrame;
  int totalFrames;

  Recorder();

  void StartPlayback(FilmCamera *cam);
  void UpdatePlayback(FilmCamera *cam, float dt);
  void StopPlayback();

  void DrawPlaybackUI() const;
};
