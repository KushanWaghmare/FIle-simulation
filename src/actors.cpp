/*
 * actors.cpp — Mannequin-style actor rendering with poses
 */

#include "actors.h"
#include <cmath>

static Color colors[] = {
    {100, 149, 237, 255}, // cornflower blue
    {255, 127, 80, 255},  // coral
    {60, 179, 113, 255},  // medium sea green
    {218, 112, 214, 255}, // orchid
    {255, 215, 0, 255},   // gold
};

Actor::Actor(int id, Vector3 pos)
    : id(id), position(pos), rotationY(0), pose(ActorPose::STANDING),
      selected(false), scale(1.0f) {
  name = "Actor " + std::to_string(id);
  bodyColor = colors[(id - 1) % 5];
}

void Actor::SetPose(ActorPose p) { pose = p; }

void Actor::Draw() const {
  DrawFloorMark();

  switch (pose) {
  case ActorPose::STANDING:
    DrawStanding();
    break;
  case ActorPose::SITTING:
    DrawSitting();
    break;
  case ActorPose::WALKING:
    DrawWalking();
    break;
  case ActorPose::ARMS_OUT:
    DrawArmsOut();
    break;
  }
}

void Actor::DrawHead(Vector3 headPos) const {
  Color headCol = {(unsigned char)(bodyColor.r + 40),
                   (unsigned char)(bodyColor.g + 40),
                   (unsigned char)(bodyColor.b + 40), 255};
  DrawSphere(headPos, 0.22f * scale, headCol);
  if (selected) {
    DrawSphereWires(headPos, 0.25f * scale, 8, 8, {255, 200, 50, 200});
  }
}

void Actor::DrawFloorMark() const {
  // Floor tape mark (T-shape)
  Color markColor =
      selected ? Color{255, 200, 50, 150} : Color{255, 255, 255, 80};
  DrawCube({position.x, 0.01f, position.z}, 0.6f, 0.01f, 0.05f, markColor);
  DrawCube({position.x, 0.01f, position.z + 0.15f}, 0.05f, 0.01f, 0.35f,
           markColor);
}

void Actor::DrawStanding() const {
  float s = scale;
  Vector3 p = position;

  // Torso
  DrawCube({p.x, p.y + 1.2f * s, p.z}, 0.5f * s, 0.7f * s, 0.25f * s,
           bodyColor);
  // Hips
  DrawCube({p.x, p.y + 0.75f * s, p.z}, 0.45f * s, 0.2f * s, 0.25f * s,
           bodyColor);
  // Left leg
  DrawCube({p.x - 0.12f, p.y + 0.35f * s, p.z}, 0.15f * s, 0.7f * s, 0.15f * s,
           bodyColor);
  // Right leg
  DrawCube({p.x + 0.12f, p.y + 0.35f * s, p.z}, 0.15f * s, 0.7f * s, 0.15f * s,
           bodyColor);
  // Left arm
  DrawCube({p.x - 0.38f * s, p.y + 1.1f * s, p.z}, 0.12f * s, 0.6f * s,
           0.12f * s, bodyColor);
  // Right arm
  DrawCube({p.x + 0.38f * s, p.y + 1.1f * s, p.z}, 0.12f * s, 0.6f * s,
           0.12f * s, bodyColor);
  // Head
  DrawHead({p.x, p.y + 1.75f * s, p.z});
}

void Actor::DrawSitting() const {
  float s = scale;
  Vector3 p = position;

  // Torso (upright)
  DrawCube({p.x, p.y + 1.0f * s, p.z}, 0.5f * s, 0.6f * s, 0.25f * s,
           bodyColor);
  // Thighs (horizontal)
  DrawCube({p.x - 0.12f, p.y + 0.65f * s, p.z + 0.2f * s}, 0.15f * s, 0.12f * s,
           0.5f * s, bodyColor);
  DrawCube({p.x + 0.12f, p.y + 0.65f * s, p.z + 0.2f * s}, 0.15f * s, 0.12f * s,
           0.5f * s, bodyColor);
  // Lower legs (vertical down)
  DrawCube({p.x - 0.12f, p.y + 0.3f * s, p.z + 0.45f * s}, 0.12f * s, 0.6f * s,
           0.12f * s, bodyColor);
  DrawCube({p.x + 0.12f, p.y + 0.3f * s, p.z + 0.45f * s}, 0.12f * s, 0.6f * s,
           0.12f * s, bodyColor);
  // Arms resting on lap
  DrawCube({p.x - 0.32f * s, p.y + 0.95f * s, p.z}, 0.12f * s, 0.5f * s,
           0.12f * s, bodyColor);
  DrawCube({p.x + 0.32f * s, p.y + 0.95f * s, p.z}, 0.12f * s, 0.5f * s,
           0.12f * s, bodyColor);
  // Head
  DrawHead({p.x, p.y + 1.5f * s, p.z});
}

void Actor::DrawWalking() const {
  float s = scale;
  Vector3 p = position;

  // Torso (slight lean)
  DrawCube({p.x, p.y + 1.2f * s, p.z}, 0.5f * s, 0.7f * s, 0.25f * s,
           bodyColor);
  // Left leg forward
  DrawCube({p.x - 0.12f, p.y + 0.4f * s, p.z + 0.15f * s}, 0.15f * s, 0.7f * s,
           0.15f * s, bodyColor);
  // Right leg back
  DrawCube({p.x + 0.12f, p.y + 0.4f * s, p.z - 0.15f * s}, 0.15f * s, 0.7f * s,
           0.15f * s, bodyColor);
  // Left arm back (opposite leg)
  DrawCube({p.x - 0.38f * s, p.y + 1.1f * s, p.z - 0.1f * s}, 0.12f * s,
           0.55f * s, 0.12f * s, bodyColor);
  // Right arm forward
  DrawCube({p.x + 0.38f * s, p.y + 1.1f * s, p.z + 0.1f * s}, 0.12f * s,
           0.55f * s, 0.12f * s, bodyColor);
  // Head
  DrawHead({p.x, p.y + 1.75f * s, p.z});
}

void Actor::DrawArmsOut() const {
  float s = scale;
  Vector3 p = position;

  // Torso
  DrawCube({p.x, p.y + 1.2f * s, p.z}, 0.5f * s, 0.7f * s, 0.25f * s,
           bodyColor);
  // Legs
  DrawCube({p.x - 0.15f, p.y + 0.35f * s, p.z}, 0.15f * s, 0.7f * s, 0.15f * s,
           bodyColor);
  DrawCube({p.x + 0.15f, p.y + 0.35f * s, p.z}, 0.15f * s, 0.7f * s, 0.15f * s,
           bodyColor);
  // Arms out (T-pose, horizontal)
  DrawCube({p.x - 0.55f * s, p.y + 1.3f * s, p.z}, 0.5f * s, 0.12f * s,
           0.12f * s, bodyColor);
  DrawCube({p.x + 0.55f * s, p.y + 1.3f * s, p.z}, 0.5f * s, 0.12f * s,
           0.12f * s, bodyColor);
  // Head
  DrawHead({p.x, p.y + 1.75f * s, p.z});
}

// ── ActorManager ─────────────────────────────────────────────────

ActorManager::ActorManager() : activeActorIdx(-1) {}

Actor &ActorManager::AddActor(Vector3 pos) {
  int id = (int)actors.size() + 1;
  actors.emplace_back(id, pos);
  return actors.back();
}

void ActorManager::RemoveActor(int idx) {
  if (idx >= 0 && idx < (int)actors.size()) {
    actors.erase(actors.begin() + idx);
    if (activeActorIdx >= (int)actors.size())
      activeActorIdx = actors.empty() ? -1 : (int)actors.size() - 1;
  }
}

void ActorManager::SelectActor(int idx) {
  for (auto &a : actors)
    a.selected = false;
  if (idx >= 0 && idx < (int)actors.size()) {
    activeActorIdx = idx;
    actors[idx].selected = true;
  }
}

Actor *ActorManager::GetActiveActor() {
  if (activeActorIdx >= 0 && activeActorIdx < (int)actors.size())
    return &actors[activeActorIdx];
  return nullptr;
}

void ActorManager::DrawAll() const {
  for (const auto &a : actors) {
    a.Draw();
  }
}
