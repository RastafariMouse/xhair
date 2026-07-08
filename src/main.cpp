#include <iostream>
#include "Window/Window.h"
#include "Menu/Menu.h"
#include "File/File.h"

int main() {
    if (!File::Init())
        return 1;

    if (!window.Init())
        return 1;

    window.ImGuiCreateContext();

    while (window.IsRunning()) {
        window.PollEvents();

        window.ImGuiNewFrame();

        Menu::Init();

        window.ImGuiRender();
    }

    window.Destroy();
}