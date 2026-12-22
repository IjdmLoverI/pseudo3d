// Copyright 2018-2022 OneLoneCoder.com (original tutorial code). Changes by IjdmLoverI.
// Used under the OLC-3 licence: see the LICENSE file for the full conditions.
// Console 3D maze for Windows: keyboard, timing and drawing live here.
// The maze, ray casting and picture are in maze.hpp.
// Based on the "Command Line FPS" tutorial by javidx9 (OneLoneCoder.com).
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "maze.hpp"

namespace {

constexpr int kScreenWidth = 120;
constexpr int kScreenHeight = 40;

// Encode a picture as UTF-8 text, one line per row.
std::string to_utf8(const std::vector<wchar_t>& screen, int width, int height) {
    std::string out;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const unsigned c = static_cast<unsigned>(screen[static_cast<std::size_t>(y * width + x)]);
            if (c < 0x80) {
                out += static_cast<char>(c);
            } else if (c < 0x800) {
                out += static_cast<char>(0xC0 | (c >> 6));
                out += static_cast<char>(0x80 | (c & 0x3F));
            } else {
                out += static_cast<char>(0xE0 | (c >> 12));
                out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (c & 0x3F));
            }
        }
        out += '\n';
    }
    return out;
}

bool down(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "--frame") == 0) {
        // One picture from a fixed position, as UTF-8 text. Used for the README.
        maze::Player p;
        p.x = 6.0f;
        p.y = 6.0f;
        p.a = 1.2f;
        const std::string text = to_utf8(maze::render(p, kScreenWidth, kScreenHeight, 60.0f), kScreenWidth, kScreenHeight);
        std::fwrite(text.data(), 1, text.size(), stdout);
        return 0;
    }

    HANDLE original = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr);
    if (console == INVALID_HANDLE_VALUE) return 1;
    SetConsoleActiveScreenBuffer(console);

    maze::Player player;
    auto last = std::chrono::steady_clock::now();
    for (;;) {
        const auto now = std::chrono::steady_clock::now();
        const float dt = std::min(std::chrono::duration<float>(now - last).count(), 0.1f);
        last = now;

        // Ignore keys while another window has the focus.
        const bool focused = GetForegroundWindow() == GetConsoleWindow();
        if (focused && (down(VK_ESCAPE) || down('Q'))) break;

        maze::Keys keys;
        if (focused) {
            keys.left = down('A') || down(VK_LEFT);
            keys.right = down('D') || down(VK_RIGHT);
            keys.forward = down('W') || down(VK_UP);
            keys.back = down('S') || down(VK_DOWN);
        }
        maze::update(player, keys, dt);

        const std::vector<wchar_t> screen = maze::render(player, kScreenWidth, kScreenHeight, maze::fps_from_dt(dt));
        DWORD written = 0;
        WriteConsoleOutputCharacterW(console, screen.data(), static_cast<DWORD>(screen.size()), {0, 0}, &written);
        Sleep(16);
    }

    SetConsoleActiveScreenBuffer(original);
    CloseHandle(console);
    return 0;
}
