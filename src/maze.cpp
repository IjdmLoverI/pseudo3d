// Copyright 2018-2022 OneLoneCoder.com (original tutorial code). Changes by IjdmLoverI.
// Used under the OLC-3 licence: see the LICENSE file for the full conditions.
#include "maze.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <utility>

namespace maze {

namespace {

constexpr const char* kMap[kMapHeight] = {
    "################",
    "#..............#",
    "#..............#",
    "#.........#....#",
    "#.........#....#",
    "#..............#",
    "#..............#",
    "#........#######",
    "#..............#",
    "#..............#",
    "#..............#",
    "#..............#",
    "################",
};

}  // namespace

bool is_wall(int x, int y) {
    if (x < 0 || x >= kMapWidth || y < 0 || y >= kMapHeight) return true;
    return kMap[y][x] == '#';
}

void update(Player& p, const Keys& k, float dt) {
    if (k.left) p.a += kTurnSpeed * dt;
    if (k.right) p.a -= kTurnSpeed * dt;
    float dir = 0.0f;
    if (k.forward) dir += 1.0f;
    if (k.back) dir -= 1.0f;
    if (dir == 0.0f) return;
    const float nx = p.x + std::sin(p.a) * kMoveSpeed * dt * dir;
    const float ny = p.y + std::cos(p.a) * kMoveSpeed * dt * dir;
    if (!is_wall(static_cast<int>(nx), static_cast<int>(ny))) {
        p.x = nx;
        p.y = ny;
    }
}

Hit cast_ray(const Player& p, float ray_angle) {
    Hit hit;
    const float eye_x = std::sin(ray_angle);
    const float eye_y = std::cos(ray_angle);
    float dist = 0.0f;
    while (dist < kDepth) {
        dist += 0.1f;
        const int tx = static_cast<int>(p.x + eye_x * dist);
        const int ty = static_cast<int>(p.y + eye_y * dist);
        if (tx < 0 || tx >= kMapWidth || ty < 0 || ty >= kMapHeight) {
            dist = kDepth;  // left the map: treat as the far limit
            break;
        }
        if (!is_wall(tx, ty)) continue;

        // Look at the four corners of the wall block. If one of them is
        // almost exactly in line with the ray, draw an edge there.
        std::vector<std::pair<float, float>> corners;  // distance, dot product
        for (int cx = 0; cx < 2; ++cx) {
            for (int cy = 0; cy < 2; ++cy) {
                const float vy = static_cast<float>(ty + cy) - p.y;
                const float vx = static_cast<float>(tx + cx) - p.x;
                const float d = std::sqrt(vx * vx + vy * vy);
                const float dot = (eye_x * vx / d) + (eye_y * vy / d);
                corners.emplace_back(d, dot);
            }
        }
        std::sort(corners.begin(), corners.end(),
                  [](const auto& l, const auto& r) { return l.first < r.first; });
        constexpr float kBound = 0.005f;
        // Only the two nearest corners can be seen.
        for (std::size_t i = 0; i < 2; ++i) {
            const float dot = std::clamp(corners[i].second, -1.0f, 1.0f);
            if (std::acos(dot) < kBound) hit.edge = true;
        }
        break;
    }
    hit.distance = dist;
    return hit;
}

float fps_from_dt(float dt) {
    return dt > 0.0f ? 1.0f / dt : 0.0f;
}

std::vector<wchar_t> render(const Player& p, int width, int height, float fps) {
    std::vector<wchar_t> screen(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), L' ');
    auto at = [&](int x, int y) -> wchar_t& {
        return screen[static_cast<std::size_t>(y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)];
    };

    for (int x = 0; x < width; ++x) {
        const float ray_angle = (p.a + kFov / 2.0f) - (static_cast<float>(x) / static_cast<float>(width)) * kFov;
        const Hit hit = cast_ray(p, ray_angle);
        const float dist = hit.distance;

        const int ceiling = static_cast<int>(static_cast<float>(height) / 2.0f - static_cast<float>(height) / dist);
        const int floor_row = height - ceiling;

        wchar_t shade = L' ';
        if (dist <= kDepth / 4.0f) shade = 0x2588;       // full block
        else if (dist < kDepth / 3.0f) shade = 0x2593;
        else if (dist < kDepth / 2.0f) shade = 0x2592;
        else if (dist < kDepth) shade = 0x2591;
        if (hit.edge) shade = L' ';

        for (int y = 0; y < height; ++y) {
            if (y <= ceiling) {
                at(x, y) = L' ';
            } else if (y <= floor_row) {
                at(x, y) = shade;
            } else {
                const float b = 1.0f - ((static_cast<float>(y) - static_cast<float>(height) / 2.0f) /
                                        (static_cast<float>(height) / 2.0f));
                wchar_t f = L' ';
                if (b < 0.25f) f = L'#';
                else if (b < 0.5f) f = L'x';
                else if (b < 0.75f) f = L'.';
                else if (b < 0.9f) f = L'-';
                at(x, y) = f;
            }
        }
    }

    char status[64];
    std::snprintf(status, sizeof status, "X=%3.2f, Y=%3.2f, A=%3.2f, FPS=%3.2f", static_cast<double>(p.x),
                  static_cast<double>(p.y), static_cast<double>(p.a), static_cast<double>(fps));
    for (int i = 0; status[i] != '\0' && i < width; ++i) at(i, 0) = static_cast<wchar_t>(status[i]);
    return screen;
}

}  // namespace maze
