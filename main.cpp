#include <GuiBuilder.h>
#include "Controller.h"

int main() {
    Controller controller;

    // resolution of the window appropriate for full hd (1920x1080)
    // in case of other display resolution, window will be scaled automatically
    GuiBuilder guiBuilder(350, 70, &controller);
    guiBuilder.WindowInit();
    guiBuilder.RunGui();
    return 0;
}