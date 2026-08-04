// Copyright (c) 2026 Stefan Koelle (https://stefankoelle.de) - MIT License
#include "calendar_detail_screen.h"
#include <M5Stack.h>
#include "../../include/theme.h"
#include "../../include/text_utils.h"
#include "../../include/date_utils.h"
#include "../icons/icons.h"
#include "../api/calendar_api.h"

namespace {
    CalendarData lastCalendar;
    bool ok = false;
}

void renderCalendarDetailScreen(bool forceRefresh) {
    if (forceRefresh || !ok) {
        CalendarData c = fetchCalendar();
        ok = c.valid;
        if (c.valid) lastCalendar = c;
    }

    M5.Lcd.fillScreen(Theme::BG);
    M5.Lcd.setTextColor(Theme::TEXT, Theme::BG);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(10, 10);
    M5.Lcd.print("Alle Termine");

    if (!ok) {
        Icons::drawRetryIcon(30, 60, 12);
        M5.Lcd.setTextColor(Theme::TEXT_DIM, Theme::BG);
        M5.Lcd.setCursor(50, 55);
        M5.Lcd.print("Keine Verbindung");
        return;
    }

    // Taller rows + separator line between entries for clearer name/time
    // pairing than the previous cramped layout.
    int y = 38;
    const int rowH = 24;

    for (const auto &ev : lastCalendar.events) {
        if (y > 215) break;

        M5.Lcd.setTextColor(Theme::TEXT, Theme::BG);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(10, y);
        M5.Lcd.print(sanitizeGermanText(ev.summary.substring(0, 24)));

        M5.Lcd.setTextColor(Theme::ACCENT_CALENDAR, Theme::BG);
        M5.Lcd.setCursor(10, y + 11);
        M5.Lcd.print(DateUtils::formatShortDE(ev.startAt, ev.allDay));

        M5.Lcd.drawFastHLine(10, y + rowH - 4, Theme::SCREEN_W - 20, Theme::BG_CARD);

        y += rowH;
    }

    M5.Lcd.setTextColor(Theme::TEXT_DIM, Theme::BG);
    M5.Lcd.setCursor(10, 228);
    M5.Lcd.print("A:Wetter  B:Home  C:MVG");
}
