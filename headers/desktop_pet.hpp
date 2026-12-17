#pragma once

#include <windows.h>
#include "render.hpp"
#include "sprites.hpp"
#include "types.hpp"

constexpr COLORREF COLOR_KEY = RGB(255, 0, 255);

class DesktopPet {
    private:
        HWND hwnd = nullptr;
        Size window_size = { 0, 0 };

        void place_top_taskbar();
        void paint();

        LRESULT handle(UINT msg, WPARAM wParam, LPARAM lParam);
        static LRESULT CALLBACK wnd_proc(HWND, UINT, WPARAM, LPARAM);
    
    protected:
        int min_x = 0;
        int max_x = 0;

        virtual void on_timer(UINT_PTR id) {}
        virtual void on_left_click() {}
        virtual void on_right_click();
        virtual void draw(HDC hdc) = 0;

        Position get_position() const {
            RECT r;
            GetWindowRect(this->hwnd, &r);
            return { r.left, r.top };
        }

        void move_to(Position target_pos);
        void set_timer(UINT_PTR id, UINT duration_ms);
        void kill_timer(UINT_PTR id);
        void redraw();
    
    public:
        virtual ~DesktopPet() = default;
        void create(LPCWSTR name, Size window_size);
};
