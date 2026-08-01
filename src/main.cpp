#include <M5Stack.h>
#include <WiFi.h>
#include "../include/secrets.h"
#include "../include/theme.h"
#include "screens/screen_base.h"
#include "screens/home_screen.h"
#include "screens/weather_detail_screen.h"
#include "screens/calendar_detail_screen.h"
#include "screens/mvg_screen.h"

namespace {
    ScreenId currentScreen = ScreenId::HOME;
    unsigned long lastInteractionMs = 0;
    const unsigned long IDLE_TIMEOUT_MS = 5UL * 60UL * 1000UL; // 5 minutes

    bool wifiConnected = false;

    void connectWifi() {
        M5.Lcd.fillScreen(Theme::BG);
        M5.Lcd.setTextColor(Theme::TEXT, Theme::BG);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(10, 100);
        M5.Lcd.print("Verbinde mit WLAN...");

        WiFi.mode(WIFI_STA);
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

        unsigned long start = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
            delay(300);
            M5.Lcd.print(".");
        }

        wifiConnected = (WiFi.status() == WL_CONNECTED);

        M5.Lcd.fillScreen(Theme::BG);
        M5.Lcd.setCursor(10, 100);
        if (wifiConnected) {
            M5.Lcd.setTextColor(Theme::ACCENT_SBAHN, Theme::BG);
            M5.Lcd.print("WLAN verbunden");
        } else {
            M5.Lcd.setTextColor(Theme::ACCENT_ERROR, Theme::BG);
            M5.Lcd.print("WLAN fehlgeschlagen");
        }
        delay(1000);
    }

    void renderCurrentScreen(bool forceRefresh = false) {
        switch (currentScreen) {
            case ScreenId::HOME:
                renderHomeScreen(forceRefresh);
                break;
            case ScreenId::WEATHER_DETAIL:
                renderWeatherDetailScreen(forceRefresh);
                break;
            case ScreenId::CALENDAR_DETAIL:
                renderCalendarDetailScreen(forceRefresh);
                break;
            case ScreenId::MVG:
                renderMvgScreen(forceRefresh);
                break;
        }
    }

    void goToScreen(ScreenId screen, bool forceRefresh = false) {
        currentScreen = screen;
        lastInteractionMs = millis();
        renderCurrentScreen(forceRefresh);
    }
}

void setup() {
    M5.begin();
    M5.Power.begin();
    M5.Lcd.setBrightness(200);

    connectWifi();

    lastInteractionMs = millis();
    goToScreen(ScreenId::HOME, true);
}

void loop() {
    M5.update();

    // Button A: toggle between Weather-Detail and Calendar-Detail
    if (M5.BtnA.wasPressed()) {
        if (currentScreen == ScreenId::WEATHER_DETAIL) {
            goToScreen(ScreenId::CALENDAR_DETAIL, true);
        } else {
            goToScreen(ScreenId::WEATHER_DETAIL, true);
        }
    }

    // Button B: back to Home
    if (M5.BtnB.wasPressed()) {
        goToScreen(ScreenId::HOME, true);
    }

    // Button C: go to MVG departures screen
    if (M5.BtnC.wasPressed()) {
        goToScreen(ScreenId::MVG, true);
    }

    // Idle timeout: jump back to Home after 5 minutes without any button press
    if (currentScreen != ScreenId::HOME &&
        millis() - lastInteractionMs >= IDLE_TIMEOUT_MS) {
        goToScreen(ScreenId::HOME, true);
    }

    // Background refresh ticks for screens with their own refresh interval
    if (currentScreen == ScreenId::HOME) {
        updateHomeScreen();
    }
    if (currentScreen == ScreenId::MVG) {
        updateMvgScreen();
    }

    delay(50);
}
