#pragma once
#include "imgui.h"
#include "Config/Config.h"

namespace Menu {
    inline void Style() {
        ImGuiStyle& style = ImGui::GetStyle();
        ImVec4* colors = style.Colors;

        style.WindowRounding = 7;
        style.ChildRounding = 7;
        style.PopupRounding = 7;
        style.FrameRounding = 4;
        style.GrabRounding = 6;

        style.WindowTitleAlign = {0.5f, 0.5f};

        style.FrameBorderSize = 1.0f;

        colors[ImGuiCol_WindowBg] = { 0.05, 0.05, 0.05, 0.98 };
        colors[ImGuiCol_ChildBg] = {0.08, 0.08, 0.08, 0.98};
    }
}