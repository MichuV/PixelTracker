#include "Controller.h"
#include <windows.h>

Controller::Controller(): pixelX(0), pixelY(0), isTracking(false) {}

HWND Controller::CreateOverlay() {
    int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int width  = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    HWND overlay = CreateWindowEx(
        WS_EX_TOPMOST | WS_EX_LAYERED,
        "STATIC",
        nullptr,
        WS_POPUP,
        x ,y, width, height,
        nullptr, nullptr, GetModuleHandle(nullptr), nullptr
    );

    SetLayeredWindowAttributes(overlay, 0, 1, LWA_ALPHA);
    ShowWindow(overlay, SW_SHOW);
    SetCursor(LoadCursor(nullptr, IDC_CROSS));

    return overlay;
}

void Controller::SelectPixel() {
    HWND hwnd = GetActiveWindow();
    ShowWindow(hwnd, SW_HIDE);
    HWND overlay = CreateOverlay();

    while (!(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
        Sleep(10);

    POINT point;
    GetCursorPos(&point);
    pixelX = point.x;
    pixelY = point.y;
    currentColor = PickPixelColor(pixelX, pixelY);
    isTracking = true;

    DestroyWindow(overlay);
    ShowWindow(hwnd, SW_SHOW);
}

void Controller::TrackPixel() {
    if (!isTracking) return;

    COLORREF pickedColor = PickPixelColor(pixelX, pixelY);
    if (currentColor != pickedColor) {
        isTracking = false;
        NotifyAboutChange();
    }
}

COLORREF Controller::PickPixelColor(int x, int y) {
    HDC hdc = GetDC(nullptr);
    COLORREF pickedColor = GetPixel(hdc, x, y);
    ReleaseDC(nullptr, hdc);
    return pickedColor;
}

void Controller::NotifyAboutChange() {
    Beep(750, 750);
    MessageBox(nullptr, "Tracked pixel has changed", "Tracking info", MB_OK);
}

std::string Controller::GetX() const {
    return std::to_string(pixelX);
}

std::string Controller::GetY() const {
    return std::to_string(pixelY);
}

bool Controller::IsTracking() const {
    return isTracking;
}
