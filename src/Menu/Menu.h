#pragma once
#include "imgui.h"
#include "Window/Window.h"
#include <iostream>
#include "Config/Config.h"
#include "imgui_internal.h"
#include "Style.h"
#include <string>

inline constexpr ImVec2 MENU_SIZE = {400, 735};

namespace Menu {
    void Init();
    void IsHovered();

    namespace Crosshair {
        void Cross();
        void Dot();
        void Square();
    }

    namespace Settings {
        void MenuKey();
        void ColourScheme();
        void Config();
    }
}