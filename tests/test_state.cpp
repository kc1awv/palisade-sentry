#include "AppState.h"
#include <cassert>
#include <stdint.h>

int main() {
    AppState s;
    assert(s.view == View::Health);
    assert(s.input('2') && s.view == View::Recent && s.page == 0);
    assert(s.input('b') && s.page == 1 && s.lastInput == 'B');
    assert(s.input('B') && s.page == 0);
    assert(s.input('A') && s.page == 1);
    assert(s.input('3') && s.view == View::Links && s.page == 0);
    assert(s.input('t') && s.pattern);
    assert(s.input('4') && !s.pattern && s.view == View::Health);
    assert(s.input('A') && s.page == 0);
    auto count = s.presses;
    assert(!s.input('\n') && s.presses == count);
    Debouncer b;
    assert(!b.update(true, 10, 30));
    assert(!b.update(false, 15, 30));
    assert(!b.update(true, 20, 30));
    assert(!b.update(true, 49, 30));
    assert(b.update(true, 50, 30));
    assert(!b.update(true, 100, 30));
    assert(!b.update(false, 101, 30));
    assert(!b.update(false, 131, 30));
    assert(!b.update(true, 132, 30));
    assert(b.update(true, 162, 30));
    assert(elapsed(10, UINT32_MAX - 9, 20));
    assert(!elapsed(10, UINT32_MAX - 9, 21));
}
