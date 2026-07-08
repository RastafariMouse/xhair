#include "Window.h"

bool Window::Init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }

    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(display);
    if (mode) {
        m_Size = ImVec2(mode->w, mode->h);
    }

    m_MainScale = SDL_GetDisplayContentScale(display);
    SDL_WindowFlags windowFlags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALWAYS_ON_TOP | SDL_WINDOW_TRANSPARENT | SDL_WINDOW_BORDERLESS | SDL_WINDOW_INPUT_FOCUS;
    m_Window = SDL_CreateWindow("xhair", m_Size.x, m_Size.y, windowFlags);

    if (m_Window == nullptr) {
        return false;
    }

    m_Renderer = SDL_CreateRenderer(m_Window, nullptr);
    SDL_SetRenderVSync(m_Renderer, 1);
    if (m_Renderer == nullptr) {
        return false;
    }
    SDL_SetWindowPosition(m_Window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(m_Window);

    m_Hwnd = (HWND)SDL_GetPointerProperty(
        SDL_GetWindowProperties(m_Window),
        SDL_PROP_WINDOW_WIN32_HWND_POINTER,
        nullptr
    );

    return true;
}

void Window::ImGuiCreateContext() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(m_MainScale);
    style.FontScaleDpi = m_MainScale;

    ImFont* arial = io.Fonts->AddFontFromFileTTF(
        "C:\\Windows\\Fonts\\arial.ttf",
        16.0f
    );

    ImGui_ImplSDL3_InitForSDLRenderer(m_Window, m_Renderer);
    ImGui_ImplSDLRenderer3_Init(m_Renderer);
}

void Window::PollEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);

        if (event.type == SDL_EVENT_QUIT)
            m_Running = false;
        if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(m_Window))
            m_Running = false;
    }
}

void Window::ImGuiNewFrame() {
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void Window::ImGuiRender() {
    ImGuiIO& io = ImGui::GetIO();
    ImVec4 clear_color = { 0.0f, 0.0f, 0.0f, 0.0f };

    ImGui::Render();
    SDL_SetRenderScale(m_Renderer, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
    SDL_SetRenderDrawColorFloat(m_Renderer, clear_color.x, clear_color.y, clear_color.z, clear_color.w);
    SDL_RenderClear(m_Renderer);
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), m_Renderer);
    SDL_RenderPresent(m_Renderer);
}

void Window::Destroy() {
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(m_Renderer);
    SDL_DestroyWindow(m_Window);
    SDL_Quit();
}

bool Window::IsRunning() {
    return m_Running;
}

void Window::SetClickThrough(bool state)
{
    LONG exStyle = GetWindowLong(m_Hwnd, GWL_EXSTYLE);

    if (state)
    {
        exStyle |= (WS_EX_LAYERED | WS_EX_TRANSPARENT);
    }
    else
    {
        exStyle &= ~WS_EX_TRANSPARENT;
    }

    SetWindowLong(m_Hwnd, GWL_EXSTYLE, exStyle);
}