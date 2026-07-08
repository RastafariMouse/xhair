#pragma once
#include "nlohmann/json.hpp"

struct Crosshair {
    bool Cross = false;
    float CrossColour[3] = {1.0f, 1.0f, 1.0f};
    int CrossLength = 5;
    int CrossThickness = 5;
    int CrossGap = 1;

    bool CrossOutline = false;
    float CrossOutlineColour[3] = {0.0f, 0.0f, 0.0f};
    int CrossOutlineThickness = 2;

    bool Dot = false;
    int DotRadius = 2;
    float DotColour[3] = {1.0f, 1.0f, 1.0f};

    bool DotOutline = false;
    float DotOutlineColour[3] = {0.0f, 0.0f, 0.0f};
    int DotOutlineRadius = 1;

    bool Square = false;
    float SquareColour[3] = {1.0f, 1.0f, 1.0f};
    int SquareThickness = 3;

    bool SquareOutline = false;
    float SquareOutlineColour[3] = {0.0f, 0.0f, 0.0f};
    int SquareOutlineThickness = 2;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(
        Crosshair,
        Cross,
        CrossColour,
        CrossLength,
        CrossThickness,
        CrossGap,
        CrossOutline,
        CrossOutlineColour,
        CrossOutlineThickness,
        Dot,
        DotRadius,
        DotColour,
        DotOutline,
        DotOutlineColour,
        DotOutlineRadius,
        Square,
        SquareColour,
        SquareThickness,
        SquareOutline,
        SquareOutlineColour,
        SquareOutlineThickness
    )
};

inline Crosshair crosshair;

struct Settings {
    float AccentColour[3] = {1.0f, 1.0f, 1.0f};

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(
        Settings,
        AccentColour
    );
};

inline Settings settings;