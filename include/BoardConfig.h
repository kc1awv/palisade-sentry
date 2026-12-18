#pragma once
#include <stdint.h>

namespace Board {
constexpr uint16_t Width = 400;
constexpr uint16_t Height = 240;
constexpr uint8_t Sclk = 12;
constexpr uint8_t Mosi = 11;
constexpr uint8_t Cs = 10;
constexpr uint32_t SpiHz = 2000000;
constexpr uint8_t Rotation = 0; // 0 or 2 for landscape
constexpr uint32_t RefreshMs = 500;
constexpr uint32_t ModelUpdateMs = 1000;
constexpr uint32_t DebounceMs = 30;
constexpr uint8_t Buttons[] = {4, 5, 6, 7, 15, 16};
constexpr uint8_t BuzzerReserved = 17;
constexpr uint8_t ButtonCount = sizeof(Buttons) / sizeof(Buttons[0]);
}
