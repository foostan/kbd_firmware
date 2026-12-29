// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"

#ifndef CRKBD_WATCHDOG_DISABLE
#    include "hardware/watchdog.h"

// In ms, at most 8388. A macro runs inside one main loop pass, so one that
// takes longer than this would trigger a reboot.
#    ifndef CRKBD_WATCHDOG_TIMEOUT
#        define CRKBD_WATCHDOG_TIMEOUT 8000
#    endif

// Interference can hang the firmware until the USB cable is replugged.
// The hardware watchdog reboots the half when its main loop stops running.
void keyboard_post_init_kb(void) {
    watchdog_enable(CRKBD_WATCHDOG_TIMEOUT, true);
    keyboard_post_init_user();
}

void housekeeping_task_kb(void) {
    watchdog_update();
}

// The main loop does not run while the host is asleep; this hook does.
void suspend_power_down_kb(void) {
    watchdog_update();
    suspend_power_down_user();
}
#endif
