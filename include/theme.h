// Copyright (c) 2026 Stefan Koelle (https://stefankoelle.de) - MIT License
#pragma once
#include <M5Stack.h>

namespace Theme {
    constexpr uint16_t BG        = 0x0000;
    constexpr uint16_t BG_CARD   = 0x1082;
    constexpr uint16_t TEXT      = 0xFFFF;
    constexpr uint16_t TEXT_DIM  = 0x8410;

    constexpr uint16_t ACCENT_WEATHER = 0x051D;
    constexpr uint16_t ACCENT_SUN     = 0xFEA0;
    constexpr uint16_t ACCENT_RAIN    = 0x03BF;
    constexpr uint16_t ACCENT_CALENDAR= 0x7BEF;
    constexpr uint16_t ACCENT_UBAHN   = 0x0410;
    constexpr uint16_t ACCENT_SBAHN   = 0x0540;
    constexpr uint16_t ACCENT_WARN    = 0xFB00;
    constexpr uint16_t ACCENT_ERROR   = 0xF800;
    constexpr uint16_t ACCENT_STORM   = 0xFD20;

    constexpr int SCREEN_W = 320;
    constexpr int SCREEN_H = 240;
}
