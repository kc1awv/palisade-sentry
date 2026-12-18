#pragma once
#include <stdint.h>

enum class View : uint8_t { Dashboard, Recent, Links, Health };
struct AppState {
    View view = View::Health; // Start at hardware diagnostics.
    uint8_t page = 0;
    bool pattern = false;
    char lastInput = '-';
    uint32_t presses = 0;

    uint8_t pageCount() const {
        return view == View::Recent || view == View::Links ? 2 : 1;
    }

    bool input(char key) {
        if (key >= '1' && key <= '4') {
            view = static_cast<View>(key - '1');
            page = 0;
            pattern = false;
        } else if (key == 'a' || key == 'A') {
            key = 'A';
            page = (page + pageCount() - 1) % pageCount();
        } else if (key == 'b' || key == 'B') {
            key = 'B';
            page = (page + 1) % pageCount();
        } else if (key == 't' || key == 'T') {
            key = 'T';
            pattern = !pattern;
        } else {
            return false;
        }
        lastInput = key;
        ++presses;
        return true;
    }
};

inline bool elapsed(uint32_t now, uint32_t then, uint32_t period) {
    return static_cast<uint32_t>(now - then) >= period;
}

struct Debouncer {
    bool raw = false;
    bool stable = false;
    uint32_t since = 0;

    bool update(bool pressed, uint32_t now, uint32_t debounceMs) {
        if (pressed != raw) {
            raw = pressed;
            since = now;
        }
        if (stable != raw && elapsed(now, since, debounceMs)) {
            stable = raw;
            return stable; // One event per press, not release.
        }
        return false;
    }
};
