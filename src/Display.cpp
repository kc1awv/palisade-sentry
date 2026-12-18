#include "Display.h"
#include "BoardConfig.h"
#include <stdio.h>

namespace {
constexpr uint16_t Ink = 0;
constexpr uint16_t Paper = 1;
constexpr const char *Modes[] = {"DMR", "P25", "NXDN", "M17", "YSF", "D-STAR"};
}

void Display::label(int16_t x, int16_t y, const char *text, uint8_t size) {
    lcd_.setCursor(x, y);
    lcd_.setTextSize(size);
    lcd_.setTextColor(Ink);
    lcd_.setTextWrap(false);
    lcd_.print(text);
}

void Display::header(const char *page, const char *status) {
    label(8, 8, "PALISADE SENTRY", 2);
    label(8, 30, page, 1);
    lcd_.setTextSize(1);
    int16_t x, y;
    uint16_t w, h;
    lcd_.getTextBounds(status, 0, 0, &x, &y, &w, &h);
    label(Board::Width - 8 - w, 30, status);
    lcd_.drawFastHLine(0, 44, Board::Width, Ink);
}

void Display::footer(const AppState &s) {
    lcd_.drawFastHLine(0, 214, Board::Width, Ink);
    const char *labels[] = {"1 MAIN", "2 CALLS", "3 LINKS", "4 HEALTH"};
    for (uint8_t i = 0; i < 4; ++i) {
        const int16_t x = 4 + i * 99;
        bool selected = static_cast<uint8_t>(s.view) == i;
        if (selected) lcd_.fillRect(x, 219, 95, 17, Ink);
        else lcd_.drawRect(x, 219, 95, 17, Ink);
        lcd_.setTextSize(1);
        lcd_.setTextColor(selected ? Paper : Ink);
        lcd_.setCursor(x + 6, 224);
        lcd_.print(labels[i]);
    }
}

void Display::draw(const AppState &state, const Diagnostics &diag) {
    lcd_.clearDisplayBuffer();
    if (state.pattern) {
        testPattern();
        return;
    }
    switch (state.view) {
        case View::Dashboard: header("DASHBOARD", "DEMO / OFFLINE"); dashboard(); break;
        case View::Recent: header("RECENT CALLS", "DEMO / OFFLINE"); recent(state.page); break;
        case View::Links: header("GATEWAY LINKS", "DEMO / OFFLINE"); links(state.page); break;
        case View::Health: header("DEVICE HEALTH", "HARDWARE TEST"); health(diag, state); break;
    }
    footer(state);
}

void Display::dashboard() {
    label(8, 53, "LAST HEARD / SAMPLE DATA");
    label(8, 76, "N0CALL", 4);
    label(10, 119, "DMR   TG 7", 2);
    lcd_.drawRect(8, 148, 384, 53, Ink);
    label(18, 157, "Palisade API: not connected");
    label(18, 179, "Local display bring-up only");
}

void Display::recent(uint8_t page) {
    const char *calls[] = {"N0CALL", "K0ABC", "W0XYZ", "N1ABC", "K1XYZ", "W1ABC", "N2XYZ", "K2ABC"};
    const char *modes[] = {"DMR", "P25", "NXDN", "M17", "YSF", "DMR", "P25", "NXDN"};
    label(8, 53, "CALLSIGN"); label(192, 53, "MODE"); label(304, 53, "AGE");
    lcd_.drawFastHLine(8, 65, 384, Ink);
    for (uint8_t i = 0; i < 4; ++i) {
        const uint8_t idx = page * 4 + i;
        const int16_t y = 75 + i * 28;
        label(8, y, calls[idx], 2);
        label(192, y, modes[idx], 2);
        char age[12]; snprintf(age, sizeof(age), "%us", unsigned(5 + idx * 13));
        label(304, y, age, 2);
        lcd_.drawFastHLine(8, y + 21, 384, Ink);
    }
    label(8, 196, page == 0 ? "A/B   1/2" : "A/B   2/2");
}

void Display::links(uint8_t page) {
    label(8, 53, "MODE"); label(225, 53, "CONNECTION");
    lcd_.drawFastHLine(8, 65, 384, Ink);
    for (uint8_t i = 0; i < 3; ++i) {
        const int16_t y = 79 + i * 39;
        label(8, y, Modes[page * 3 + i], 2);
        label(225, y + 4, "UNKNOWN");
        lcd_.drawFastHLine(8, y + 24, 384, Ink);
    }
    label(8, 196, page == 0 ? "A/B   1/2" : "A/B   2/2");
}

void Display::metric(int16_t y, const char *name, const char *value) {
    label(8, y, name);
    label(150, y, value);
}

void Display::health(const Diagnostics &d, const AppState &s) {
    char b[48];
    snprintf(b, sizeof(b), "%lu MiB", (unsigned long)(d.flashBytes / 1048576));
    metric(54, "FLASH", b);
    snprintf(b, sizeof(b), "%lu MiB / %s", (unsigned long)(d.psramBytes / 1048576), d.psramOkay ? "OK" : "CHECK");
    metric(72, "PSRAM", b);
    snprintf(b, sizeof(b), "%lu KiB", (unsigned long)(d.freePsram / 1024));
    metric(90, "FREE PSRAM", b);
    snprintf(b, sizeof(b), "%lu KiB", (unsigned long)(d.freeHeap / 1024));
    metric(108, "FREE HEAP", b);
    snprintf(b, sizeof(b), "%lu seconds", (unsigned long)d.uptimeSeconds);
    metric(126, "UPTIME", b);
    snprintf(b, sizeof(b), "%c / %lu events", s.lastInput, (unsigned long)s.presses);
    metric(144, "LAST INPUT", b);
    metric(162, "LCD", "400x240 / SPI 2MHz");
    metric(180, "API", "NOT CONFIGURED");
    label(8, 199, "Serial: 1-4, A/B, T (pixel test)");
}

void Display::testPattern() {
    lcd_.drawRect(0, 0, Board::Width, Board::Height, Ink);
    label(8, 8, "SENTRY / PIXEL TEST", 2);
    lcd_.fillRect(8, 37, 120, 64, Ink);
    lcd_.drawRect(140, 37, 120, 64, Ink);
    for (int x = 272; x < 392; x += 2) lcd_.drawFastVLine(x, 37, 64, Ink);
    for (int y = 112; y < 184; y += 2) lcd_.drawFastHLine(8, y, 184, Ink);
    for (int y = 112; y < 184; ++y)
        for (int x = 208; x < 392; ++x)
            if ((x + y) & 1) lcd_.drawPixel(x, y, Ink);
    label(8, 200, "T or 1-4 to return");
    lcd_.fillRect(0, Board::Height - 5, 5, 5, Ink);
    lcd_.fillRect(Board::Width - 5, Board::Height - 5, 5, 5, Ink);
}
