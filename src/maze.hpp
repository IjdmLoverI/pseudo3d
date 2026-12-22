// Copyright 2018-2022 OneLoneCoder.com (original tutorial code). Changes by IjdmLoverI.
// Used under the OLC-3 licence: see the LICENSE file for the full conditions.
// Maze rules, ray casting and the text picture.
// Based on the "Command Line FPS" tutorial by javidx9 (OneLoneCoder.com).
// No console or keyboard calls here, so this part can be tested.
#pragma once

#include <string>
#include <vector>

namespace maze {

constexpr int kMapWidth = 16;
constexpr int kMapHeight = 13;
constexpr float kFov = 3.14159265f / 4.0f;
constexpr float kDepth = 16.0f;
constexpr float kMoveSpeed = 5.0f;  // cells per second
constexpr float kTurnSpeed = 1.6f;  // radians per second

struct Player {
    float x = 8.0f;
    float y = 8.0f;
    float a = 0.0f;  // angle in radians
};

struct Keys {
    bool left = false;
    bool right = false;
    bool forward = false;
    bool back = false;
};

// True for a wall. Cells outside the map count as walls.
bool is_wall(int x, int y);

// Move and turn for dt seconds. A move into a wall is cancelled.
void update(Player& p, const Keys& k, float dt);

struct Hit {
    float distance = 0.0f;
    bool edge = false;  // the ray is close to the corner of a wall block
};

// Cast one ray from the player at a given angle.
Hit cast_ray(const Player& p, float ray_angle);

// Frames per second for one frame that took dt seconds.
float fps_from_dt(float dt);

// Draw the first-person view. Returns width * height characters, row by row.
// The first line shows the position, the angle and the frame rate.
std::vector<wchar_t> render(const Player& p, int width, int height, float fps);

}  // namespace maze
