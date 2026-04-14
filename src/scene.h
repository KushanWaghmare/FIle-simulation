/*
 * Film Simulator — 3D Film Simulation Software
 * scene.h — Studio set, outdoor environments, props
 */

#pragma once
#include "raylib.h"
#include "raymath.h"

// ── Scene backdrop types ─────────────────────────────────────────
enum class Backdrop {
    STUDIO,
    OUTDOOR,
    GREEN_SCREEN,
};

// ── A single prop in the scene ───────────────────────────────────
struct Prop {
    Vector3 position;
    Vector3 scale;
    Color   tint;
    bool    selected;

    void Draw() const;
};

// ── Scene manager ────────────────────────────────────────────────
class Scene {
public:
    Scene();

    void SetBackdrop(Backdrop bd);
    void DrawScene() const;
    void DrawGrid() const;
    void ToggleGrid();

    Backdrop GetBackdrop() const { return currentBackdrop; }
    bool     IsGridVisible() const { return showGrid; }

private:
    Backdrop currentBackdrop;
    bool showGrid;

    void DrawStudio() const;
    void DrawOutdoor() const;
    void DrawGreenScreen() const;
    void DrawTable(Vector3 pos) const;
    void DrawChair(Vector3 pos) const;
};
