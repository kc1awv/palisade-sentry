#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_SharpMem.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include "BoardConfig.h"
#include "AppState.h"
#include "Display.h"

namespace {
Adafruit_SharpMem lcd(&SPI, Board::Cs, Board::Width, Board::Height, Board::SpiHz);
Display ui(lcd);
AppState state;
Diagnostics diag{};
Debouncer buttons[Board::ButtonCount];
constexpr char keys[] = {'1', '2', '3', '4', 'A', 'B'};
bool dirty = true;
uint32_t lastModel = 0;
uint32_t lastRefresh = 0;

void collectDiagnostics() {
    diag.flashBytes = ESP.getFlashChipSize();
    diag.psramBytes = ESP.getPsramSize();
    diag.freePsram = ESP.getFreePsram();
    diag.freeHeap = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    // 64-bit timer avoids millis() rollover in uptime display.
    diag.uptimeSeconds = static_cast<uint32_t>(esp_timer_get_time() / 1000000ULL);
    diag.psramOkay = psramFound() && diag.psramBytes >= 15UL * 1024 * 1024;
}

void input(char ch) {
    if (state.input(ch)) {
        dirty = true;
        Serial.printf("Input: %c; page %u; view %u\n", state.lastInput,
                      unsigned(state.page + 1), unsigned(state.view));
    }
}
}

void setup() {
    Serial.begin(115200);
    for (uint8_t pin : Board::Buttons) pinMode(pin, INPUT_PULLUP);
    collectDiagnostics();
    Serial.println("\nPalisade Sentry / M0 hardware bring-up");
    Serial.printf("Flash: %lu bytes; PSRAM: %lu bytes; free PSRAM: %lu bytes\n",
                  (unsigned long)diag.flashBytes, (unsigned long)diag.psramBytes,
                  (unsigned long)diag.freePsram);
    Serial.printf("Free internal heap: %lu bytes\n", (unsigned long)diag.freeHeap);
    if (!diag.psramOkay) Serial.println("WARNING: expected 16 MiB PSRAM; check board configuration");
    if (diag.flashBytes != 32UL * 1024 * 1024) Serial.println("WARNING: expected 32 MiB flash");
    // Sharp Memory LCD uses active-high CS, controlled by Adafruit driver.
    SPI.begin(Board::Sclk, -1, Board::Mosi, Board::Cs);
    if (!lcd.begin()) {
        Serial.println("LCD driver initialization failed (allocation or SPI setup).");
        while (true) delay(1000);
    }
    lcd.setRotation(Board::Rotation);
    lcd.clearDisplay();
    ui.draw(state, diag);
    lcd.refresh();
    lastRefresh = lastModel = millis();
    dirty = false;
    Serial.println("LCD initialized. Check screen visually; the interface has no readback.");
    Serial.println("Commands: 1-4 select screen; A/B paginate; T toggles pixel test.");
}

void loop() {
    const uint32_t now = millis();
    for (uint8_t i = 0; i < Board::ButtonCount; ++i) {
        if (buttons[i].update(digitalRead(Board::Buttons[i]) == LOW, now, Board::DebounceMs))
            input(keys[i]);
    }
    // Bound serial processing; a busy serial stream must not starve the LCD.
    for (uint8_t i = 0; i < 16 && Serial.available(); ++i)
        input(static_cast<char>(Serial.read()));

    if (elapsed(now, lastModel, Board::ModelUpdateMs)) {
        lastModel = now;
        collectDiagnostics();
        if (state.view == View::Health && !state.pattern) dirty = true;
    }
    if (dirty) {
        ui.draw(state, diag);
        dirty = false;
    }
    // Fixed refresh cadence even with static content: refresh toggles LCD VCOM.
    // No Wi-Fi/TLS or other blocking work belongs in this loop.
    if (elapsed(now, lastRefresh, Board::RefreshMs)) {
        lastRefresh = millis();
        lcd.refresh();
    }
    delay(2);
}
