// Copyright (c) 2026 Stefan Koelle (https://stefankoelle.de) - MIT License
#include "mvg_screen.h"
#include <M5Stack.h>
#include "../../include/theme.h"
#include "../../include/text_utils.h"
#include "../icons/icons.h"
#include "../api/departures_api.h"

namespace {
    DeparturesData lastData;
    bool ok = false;
    unsigned long lastFetchMs = 0;
    const unsigned long REFRESH_INTERVAL_MS = 60UL * 1000UL;

    void doFetch() {
        DeparturesData d = fetchDepartures();
        ok = d.valid;
        if (d.valid) lastData = d;
        lastFetchMs = millis();
    }
}

void updateMvgScreen() {
    if (lastFetchMs == 0 || millis() - lastFetchMs >= REFRESH_INTERVAL_MS) doFetch();
}

void renderMvgScreen(bool forceRefresh) {
    if (forceRefresh || lastFetchMs == 0) doFetch();

    M5.Lcd.fillScreen(Theme::BG);
    M5.Lcd.setTextColor(Theme::TEXT, Theme::BG);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(10, 10);
    M5.Lcd.print("Abfahrten");

    if (!ok) {
        Icons::drawRetryIcon(30, 60, 12);
        M5.Lcd.setTextColor(Theme::TEXT_DIM, Theme::BG);
        M5.Lcd.setCursor(50, 55);
        M5.Lcd.print("Keine Verbindung");
        return;
    }

    // Slightly more vertical breathing room per row than the earlier version.
    int y = 38;
    const int rowH = 20;

    for (const auto &dep : lastData.departures) {
        if (y > 212) break;

        if (dep.type == "UBAHN") Icons::drawUBahnBadge(8, y, 16, 14);
        else Icons::drawSBahnBadge(8, y, 16, 14);

        M5.Lcd.setTextColor(Theme::TEXT, Theme::BG);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(30, y + 3);
        M5.Lcd.print(dep.line);

        M5.Lcd.setCursor(60, y + 3);
        M5.Lcd.print(sanitizeGermanText(dep.destination.substring(0, 16)));

        M5.Lcd.setCursor(190, y + 3);
        if (dep.cancelled) {
            M5.Lcd.setTextColor(Theme::ACCENT_ERROR, Theme::BG);
            M5.Lcd.print("Ausfall");
        } else {
            M5.Lcd.setTextColor(Theme::TEXT, Theme::BG);
            M5.Lcd.print(dep.timeStr);
            if (dep.delayMin > 0) {
                M5.Lcd.setTextColor(Theme::ACCENT_WARN, Theme::BG);
                M5.Lcd.printf(" +%d", dep.delayMin);
            }
        }

        y += rowH;
    }

    M5.Lcd.setTextColor(Theme::TEXT_DIM, Theme::BG);
    M5.Lcd.setCursor(10, 228);
    M5.Lcd.print("A:Wetter/Kalender  B:Home");
}
