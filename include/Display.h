#pragma once
#include <Arduino.h>
#include <Adafruit_SharpMem.h>
#include "AppState.h"

struct Diagnostics {
    uint32_t flashBytes;
    uint32_t psramBytes;
    uint32_t freePsram;
    uint32_t freeHeap;
    uint32_t uptimeSeconds;
    bool psramOkay;
};

class Display {
public:
    explicit Display(Adafruit_SharpMem &lcd) : lcd_(lcd) {}
    void draw(const AppState &state, const Diagnostics &diag);
private:
    Adafruit_SharpMem &lcd_;
    void header(const char *page, const char *status);
    void footer(const AppState &s);
    void dashboard();
    void recent(uint8_t page);
    void links(uint8_t page);
    void health(const Diagnostics &d, const AppState &s);
    void testPattern();
    void label(int16_t x, int16_t y, const char *text, uint8_t size = 1);
    void metric(int16_t y, const char *name, const char *value);
};
