#include "Menu.h"

static void s_Spacing(int spaces = 1) {
    for (int i = 0; i < spaces; i++) {
        ImGui::Spacing();
    }
}

static void s_Separator(int thickness) {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec2 oldSpacing = style.ItemSpacing;
	style.ItemSpacing.y = 1.0f;

    for (int i = 0; i < thickness; i++)
        ImGui::Separator();

	style.ItemSpacing = oldSpacing;
}

static void s_Title(const std::string& title) {
    ImGui::Text(title.c_str());
    s_Spacing();
    s_Separator(3);
    s_Spacing(2);
}

ImGuiContext& g = *GImGui;

void Menu::Init() {
    ImGui::SetNextWindowSize(MENU_SIZE);
    ImGui::Begin("xhair");

    Menu::Style();
    Menu::IsHovered();

    ImGui::ShowDemoWindow();

    if (ImGui::BeginTabBar("Tabs")) {

        if (ImGui::BeginTabItem("Crosshair")) {
            Menu::Crosshair::Cross();
            Menu::Crosshair::Dot();
            Menu::Crosshair::Square();

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Settings")) {
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::End();
}

void Menu::IsHovered() {
    POINT pt;
    GetCursorPos(&pt);

    bool inside = false;
    ImGuiContext& g = *GImGui;

    for (ImGuiWindow* window : g.Windows) {

        ImVec2 menuPos = window->Pos;
        ImVec2 menuSize = window->Size;

        inside =
            pt.x >= menuPos.x &&
            pt.x <= menuPos.x + menuSize.x &&
            pt.y >= menuPos.y &&
            pt.y <= menuPos.y + menuSize.y;

        if (inside)
            break;
    }

    window.SetClickThrough(!inside);
}

void Menu::Crosshair::Cross() {
    ImGui::BeginChild("CrossPanel", ImVec2(0, 255), true);

    ImGui::TextColored(ImVec4(1,1,1,1), "Cross");
    s_Separator(3);
    s_Spacing(2);

    ImGui::Checkbox("Enabled", &crosshair.Cross);

    ImGui::BeginDisabled(!crosshair.Cross);

    ImGui::ColorEdit3("Color", crosshair.CrossColour);
    ImGui::SliderInt("Length", &crosshair.CrossLength, 1, 15);
    ImGui::SliderInt("Gap", &crosshair.CrossGap, 1, 15);
    ImGui::SliderInt("Thickness##Cross", &crosshair.CrossThickness, 1, 15);

    ImGui::EndDisabled();

    ImGui::Checkbox("Outline", &crosshair.CrossOutline);

    ImGui::BeginDisabled(!crosshair.CrossOutline);

    ImGui::ColorEdit3("Outline Color##CrossOutline", crosshair.CrossOutlineColour);
    ImGui::SliderInt("Thickness##CrossOutline", &crosshair.CrossOutlineThickness, 1, 5);

    ImGui::EndDisabled();

    ImGui::EndChild();
}

void Menu::Crosshair::Dot() {
    ImGui::BeginChild("DotPanel", ImVec2(0, 200), true);

    ImGui::Text("Dot");
    s_Separator(3);
    s_Spacing(2);

    ImGui::Checkbox("Enabled##Dot", &crosshair.Dot);

    ImGui::BeginDisabled(!crosshair.Dot);

    ImGui::ColorEdit3("Colour##Dot", crosshair.DotColour);

    ImGui::SliderInt("Radius##Dot", &crosshair.DotRadius, 1, 15);
    ImGui::EndDisabled();

    ImGui::Checkbox("Outline##Dot", &crosshair.DotOutline);

    ImGui::BeginDisabled(!crosshair.DotOutline);
    ImGui::ColorEdit3("Outline Colour##Dot", crosshair.DotOutlineColour);

    ImGui::SliderInt("Thickness##Dot", &crosshair.DotOutlineRadius, 1, 5);

    ImGui::EndDisabled();

    ImGui::EndChild();
}

void Menu::Crosshair::Square() {
    ImGui::BeginChild("SquarePanel", ImVec2(0, 200), true);

    ImGui::Text("Square");
    s_Separator(3);
    s_Spacing(2);

    ImGui::Checkbox("Enabled##Square", &crosshair.Square);

    ImGui::BeginDisabled(!crosshair.Square);

    ImGui::ColorEdit3("Colour##Square", crosshair.SquareColour);

    ImGui::SliderInt("Thickness##Square", &crosshair.SquareThickness, 1, 15);
    ImGui::EndDisabled();

    ImGui::Checkbox("Outline##Square", &crosshair.SquareOutline);

    ImGui::BeginDisabled(!crosshair.SquareOutline);
    ImGui::ColorEdit3("Outline Colour##Square", crosshair.SquareOutlineColour);

    ImGui::SliderInt("Thickness##SquareOutline", &crosshair.SquareOutlineThickness, 1, 5);

    ImGui::EndDisabled();

    ImGui::EndChild();
}
