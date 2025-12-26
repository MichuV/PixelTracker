#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <string>
#include <windows.h>

class Controller {
private:
    int pixelX, pixelY;
    bool isTracking;
    COLORREF currentColor;

public:
    Controller();
    std::string GetX() const;
    std::string GetY() const;
    COLORREF PickPixelColor(int x, int y);
    bool IsTracking() const;
    void SelectPixel();
    void TrackPixel();
    void NotifyAboutChange();
    HWND CreateOverlay();
    ~Controller() = default;
};



#endif //CONTROLLER_H
