// Plain assert tests for the maze rules. Asserts stay on in every build type.
#undef NDEBUG
#include <cassert>
#include <cmath>
#include <cstdio>
#include <string>

#include "maze.hpp"

using namespace maze;

static bool near(float a, float b, float eps = 1e-4f) {
    return std::fabs(a - b) < eps;
}

// The map has 13 rows of 16 columns. Outside it counts as wall.
static void map_bounds() {
    assert(kMapWidth == 16 && kMapHeight == 13);
    assert(is_wall(0, 0));
    assert(is_wall(15, 12));
    assert(!is_wall(1, 1));
    assert(is_wall(-1, 5));
    assert(is_wall(5, -1));
    assert(is_wall(16, 5));
    assert(is_wall(5, 13));  // the old code treated rows 13 to 15 as part of the map
    assert(is_wall(5, 15));
    // Every wall row is solid at both ends, so no ray or step leaves the map.
    for (int y = 0; y < kMapHeight; ++y) assert(is_wall(0, y) && is_wall(kMapWidth - 1, y));
    for (int x = 0; x < kMapWidth; ++x) assert(is_wall(x, 0) && is_wall(x, kMapHeight - 1));
}

// Walking into a wall leaves the player exactly where they were.
static void wall_collision_uses_both_axes() {
    Player p;
    p.x = 14.9f;
    p.y = 5.0f;
    p.a = 1.5707963f;  // facing +x, sin = 1, cos = 0
    Keys k;
    k.forward = true;
    update(p, k, 0.1f);  // 0.5 cells: would end inside the wall at x = 15
    assert(near(p.x, 14.9f));
    assert(near(p.y, 5.0f));  // the old step back moved y by sin(a) * distance

    Player q;
    q.x = 5.0f;
    q.y = 11.9f;
    q.a = 0.0f;  // facing +y toward the bottom wall
    Keys b;
    b.back = true;
    update(q, b, 0.01f);  // moving back is away from the wall: allowed
    assert(q.y < 11.9f);

    Player r;
    r.x = 5.0f;
    r.y = 11.9f;
    r.a = 0.5f;
    Keys f;
    f.forward = true;
    update(r, f, 0.1f);  // into the bottom wall
    assert(near(r.x, 5.0f) && near(r.y, 11.9f));
}

// Turning speed depends on time, not on the number of frames.
static void turning_is_time_based() {
    Player a, b;
    Keys k;
    k.left = true;
    for (int i = 0; i < 10; ++i) update(a, k, 0.01f);
    update(b, k, 0.1f);
    assert(near(a.a, b.a));
    assert(near(a.a, kTurnSpeed * 0.1f));
    Keys r;
    r.right = true;
    update(a, r, 0.1f);
    assert(near(a.a, 0.0f));
}

// The frame rate is one divided by the frame time.
static void fps_value() {
    assert(near(fps_from_dt(1.0f / 60.0f), 60.0f, 0.01f));
    assert(near(fps_from_dt(0.5f), 2.0f));
    assert(fps_from_dt(0.0f) == 0.0f);
    const auto s = render(Player{}, 120, 40, 60.0f);
    std::string top;
    for (int i = 0; i < 60; ++i) top += static_cast<char>(s[static_cast<std::size_t>(i)]);
    assert(top.find("FPS=60.00") != std::string::npos);
}

// The picture is complete: width * height cells, no stray zero cells.
static void picture_shape() {
    const auto s = render(Player{}, 120, 40, 60.0f);
    assert(s.size() == 120u * 40u);
    for (wchar_t c : s) assert(c != L'\0');
    // Looking at the wall from close up fills the middle with blocks.
    Player p;
    p.x = 8.5f;
    p.y = 11.0f;
    p.a = 0.0f;
    const auto w = render(p, 120, 40, 60.0f);
    assert(w[20u * 120u + 60u] == 0x2588);
}

// An edge is drawn where a ray runs along a block corner. The corners at
// the far side of a block were once checked in the wrong place.
static void corner_edges() {
    Player p;
    p.x = 12.5f;
    p.y = 1.5f;
    // Corner (11, 3) belongs to the wall block at (10, 3). Aim very slightly left of it.
    const float vx = 11.0f - p.x;
    const float vy = 3.0f - p.y;
    const float angle = std::atan2(vx, vy) + 0.0005f;
    const Hit h = cast_ray(p, angle);
    assert(h.edge);
    // A ray at the middle of a wall face is not an edge.
    const Hit m = cast_ray(p, std::atan2(10.5f - p.x, 3.0f - p.y));
    assert(!m.edge);
    assert(m.distance < kDepth);
}

// A ray in a closed room always stops at a wall.
static void rays_stop() {
    Player p;
    for (int i = 0; i < 360; ++i) {
        const Hit h = cast_ray(p, static_cast<float>(i) * 0.01745f);
        assert(h.distance > 0.0f && h.distance <= kDepth);
    }
}

int main() {
    map_bounds();
    wall_collision_uses_both_axes();
    turning_is_time_based();
    fps_value();
    picture_shape();
    corner_edges();
    rays_stop();
    std::puts("all pseudo3d tests passed");
    return 0;
}
