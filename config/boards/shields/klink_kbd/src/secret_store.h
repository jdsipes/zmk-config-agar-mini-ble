#pragma once

#include <stdint.h>
#include <stdbool.h>

/* ~64 characters worth of press+release events, kept well under the 32KB
 * settings/NVS partition shared with BLE bonding data. */
#define SECRET_MAX_EVENTS 128

struct secret_event {
    /* Raw encoded value taken verbatim from a &secret_key binding's param1 —
     * identical in shape to what &kp would have received, so it round-trips
     * through raise_zmk_keycode_state_changed_from_encoded() unmodified. */
    uint32_t param;
    uint8_t pressed;
} __packed;

struct secret_buffer {
    uint16_t count;
    struct secret_event events[SECRET_MAX_EVENTS];
} __packed;

extern struct secret_buffer secret_buf;

/* Appends an event when a recording session is active; no-op otherwise.
 * Defined in behavior_secret_ctrl.c, which owns recording state. */
void secret_capture_event(uint32_t param, bool pressed);

/* Cancels any in-progress playback. Safe to call when not playing.
 * Defined in behavior_secret_play.c. */
void secret_play_cancel(void);
