/*
 * actors.h — Actor/mannequin placement and poses
 */

#pragma once
#include "raylib.h"
#include <string>
#include <vector>

enum class ActorPose {
  STANDING,
  SITTING,
  WALKING,
  ARMS_OUT,
};

struct Actor {
  int id;
  std::string name;
  Vector3 position;
  float rotationY;
  ActorPose pose;
  Color bodyColor;
  bool selected;
  float scale;

  Actor(int id, Vector3 pos);

  void Draw() const;
  void SetPose(ActorPose p);

private:
  void DrawStanding() const;
  void DrawSitting() const;
  void DrawWalking() const;
  void DrawArmsOut() const;
  void DrawHead(Vector3 headPos) const;
  void DrawFloorMark() const;
};

class ActorManager {
public:
  std::vector<Actor> actors;
  int activeActorIdx;

  ActorManager();

  Actor &AddActor(Vector3 pos);
  void RemoveActor(int idx);
  void SelectActor(int idx);
  Actor *GetActiveActor();

  void DrawAll() const;
  int GetCount() const { return (int)actors.size(); }
};
