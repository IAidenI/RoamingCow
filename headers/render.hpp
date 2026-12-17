#pragma once

#include <windows.h>
#include "sprite.hpp"
#include "types.hpp"

template <int W, int H>
void draw_sprite(HDC hdc, Position pos, const Sprite<W, H>& sprite, int scale, bool flip = false) {
    HBRUSH brush = (HBRUSH)GetStockObject(DC_BRUSH);

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            int sx = flip ? (W - 1 - x) : x;
            DWORD c = sprite.pixels[y * W + sx];
            if (c == SPRITE_TRANSPARENT) continue;

            RECT r = {
                pos.x + x * scale,       pos.y + y * scale,
                pos.x + (x + 1) * scale, pos.y + (y + 1) * scale
            };
            SetDCBrushColor(hdc, c);
            FillRect(hdc, &r, brush);
        }
    }
}
