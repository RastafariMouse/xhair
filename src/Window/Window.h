#pragma once
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include "SDL3/SDL.h"
#include <Windows.h>

class Window {
public:
    Window() = default;

    bool Init();
    void ImGuiCreateContext();
    void PollEvents();
    void ImGuiNewFrame();
    void ImGuiRender();
    void Destroy();

    void SetClickThrough(bool state);
    bool IsRunning();

private:
    SDL_Window* m_Window = nullptr;
    SDL_Renderer* m_Renderer = nullptr;
    float m_MainScale = 0;
    bool m_Running = true;
    HWND m_Hwnd = NULL;
    ImVec2 m_Size = {};
};

inline Window window;