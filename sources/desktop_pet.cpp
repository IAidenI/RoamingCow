#include "../headers/desktop_pet.hpp"

/* === PRIVATE === */
void DesktopPet::place_top_taskbar() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    
    RECT r_taskbar;
    GetWindowRect(taskbar, &r_taskbar);
    this->min_x = r_taskbar.left;
    this->max_x = r_taskbar.right - this->window_size.width;

    this->move_to({ r_taskbar.left, r_taskbar.top - this->window_size.height });
}

void DesktopPet::paint() {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT rc;
    GetClientRect(hwnd, &rc);
    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HGDIOBJ old = SelectObject(mem, bmp);

    SetDCBrushColor(mem, COLOR_KEY);
    FillRect(mem, &rc, (HBRUSH)GetStockObject(DC_BRUSH));
    this->draw(mem);
    BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);

    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);

    EndPaint(hwnd, &ps);
}

LRESULT DesktopPet::handle(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_TIMER:       this->on_timer(wParam); return 0;
        case WM_LBUTTONDOWN: this->on_left_click(); return 0;
        case WM_RBUTTONDOWN: this->on_right_click(); return 0;
        case WM_PAINT:       this->paint();          return 0;
        case WM_ERASEBKGND:                          return 1;
        case WM_DESTROY:     PostQuitMessage(0);     return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK DesktopPet::wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* self = static_cast<DesktopPet*>(reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        self->hwnd = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }

    auto* self = reinterpret_cast<DesktopPet*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    return self ? self->handle(msg, wParam, lParam) : DefWindowProcW(hwnd, msg, wParam, lParam);
}

/* === PROTECTED === */
void DesktopPet::on_right_click() {
    PostQuitMessage(0);
}

void DesktopPet::move_to(Position target_pos) {
    SetWindowPos(this->hwnd, HWND_TOP, target_pos.x, target_pos.y, this->window_size.width, this->window_size.height, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void DesktopPet::set_timer(UINT_PTR id, UINT duration_ms) {
    SetTimer(this->hwnd, id, duration_ms, nullptr);
}

void DesktopPet::kill_timer(UINT_PTR id) {
    KillTimer(this->hwnd, id);
}

void DesktopPet::redraw() {
    InvalidateRect(this->hwnd, nullptr, false);
}

/* === PUBLIC === */
void DesktopPet::create(LPCWSTR name, Size window_size) {
    this->window_size = window_size;

    // Register window class
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = wnd_proc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = name;
    wc.hbrBackground = CreateSolidBrush(COLOR_KEY);
    RegisterClassExW(&wc);

    // Create window
    this->hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, name, name, WS_POPUP, 500, 500, this->window_size.width, this->window_size.height, nullptr, nullptr, GetModuleHandle(nullptr), this);
    if (this->hwnd == nullptr) return;

    SetLayeredWindowAttributes(this->hwnd, COLOR_KEY, 0, LWA_COLORKEY);

    ShowWindow(this->hwnd, SW_SHOW);
    
    place_top_taskbar();
}
