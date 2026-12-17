#pragma once

#include <windows.h>
#include <array>

constexpr DWORD SPRITE_TRANSPARENT = 0xFF000000;

template <int W, int H>
struct Sprite {
    static constexpr int width  = W;
    static constexpr int height = H;
    DWORD pixels[W * H];
};
