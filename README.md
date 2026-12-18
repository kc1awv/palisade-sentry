# Palisade Sentry — S3 hardware bring-up (M0)

Fresh firmware for ESP32-S3-DevKitC-1-N32R16V and Adafruit Sharp Memory LCD product 4694. This first milestone is intentionally offline: validate flash, PSRAM, hardware SPI, VCOM refresh, display geometry and inputs before HTTPS enters the picture.

## Wiring

Disconnect USB power before wiring. Use board GPIO labels, not header positions.

| Sharp breakout | ESP32-S3 |
|---|---|
| VIN | 3V3 |
| GND | GND |
| CLK | GPIO12 |
| DI | GPIO11 |
| CS | GPIO10 |
| 3V3 (regulator output) | leave disconnected |

No MISO is needed. Use short wires. No backlight is built in. Do not use GPIO35–37 on this module. If the panel is upside down, change Board::Rotation from 0 to 2. LCD driver init is not a panel communication test because there is no readback.

Optional normally-open pushbuttons: GPIO4/5/6/7 = screens 1/2/3/4, GPIO15/16 = A/B; connect each switch between GPIO and GND. Internal pull-ups are enabled. GPIO17 is reserved, not driven.

## Build

Open this directory in VS Code with PlatformIO installed. Start with the DevKit USB-to-UART connector, not native USB. Check the serial port using `pio device list`.

```sh
pio run
pio run -t upload
pio device monitor -b 115200
```

If needed add `--upload-port /dev/ttyUSB0` to upload and `--port /dev/ttyUSB0` to monitor (use your actual device). If flashing cannot enter bootloader, hold BOOT, tap RESET, release BOOT, retry.

The 32 MiB partition table reserves two 8 MiB OTA application slots, NVS, LittleFS and a crash dump. OTA itself is not implemented. The octal flash / PSRAM options are specific to the N32R16V; do not flash this configuration on a different module without checking its specifications. If the PlatformIO toolchain rejects the OPI/32 MiB options, capture the complete build output; do not blindly substitute QIO.

## Acceptance checks

1. Serial shows 33554432 bytes flash and approximately 16 MiB PSRAM (reported usable amount can be slightly lower). No reboot loop.
2. LCD starts on DEVICE HEALTH. Verify text, border and uptime.
3. Type `t` in serial monitor for solid black/white, stripes and checkerboard. Press again to return.
4. Type `1`–`4` for mock dashboard, calls, gateway links and real local device diagnostics. Type A/B for paging. Physical switches are optional.
5. Leave running for ten minutes and verify the screen and uptime stay stable. Full LCD refresh happens every 500 ms, including static screens, to maintain VCOM. Do not intentionally suspend the display loop while the panel is powered.
6. Serial / LCD should show GPIO events exactly once per press.

## Host test

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude tests/test_state.cpp -o /tmp/sentry-state-test
/tmp/sentry-state-test
```

Tests verify page bounds, input transitions, debounce and timer wraparound. They do not test electronics or Arduino builds.

## Next milestone

Add nonblocking Wi-Fi connection management, network worker and TLS trust anchor; validate actual Palisade payloads before writing endpoint parsers. Known endpoints from the Newt work include /api/v1/mqtt/lastheard?limit=8, /status, /services, /mqtt/links and /dashboard/modes (verify exact paths and schemas on your instance). Distinguish unsupported, disabled, disconnected and unknown instead of treating every mode as linking. No live API data is present in M0.

Then port IosevkaTerm 1-bit fonts, introduce the clock and idle behavior, align the firmware layout with the Sentry simulator, add persistent configuration and consider OTA.

## References

- https://www.adafruit.com/product/4694
- https://learn.adafruit.com/adafruit-sharp-memory-display-breakout/wiring
- https://github.com/adafruit/Adafruit_SHARP_Memory_Display
- https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html
- https://community.platformio.org/t/platformio-ini-for-esp32-s3-devkitc-1-n32-r16v/54069
