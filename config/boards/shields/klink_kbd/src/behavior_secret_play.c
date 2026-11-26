#define DT_DRV_COMPAT zmk_behavior_secret_play

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/events/keycode_state_changed.h>

#include "secret_store.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

/* Delay between replayed press/release events. A dedicated timer is used
 * instead of zmk_behavior_queue_add() (CONFIG_ZMK_BEHAVIORS_QUEUE_SIZE
 * defaults to only 64 slots and is shared with every other macro in the
 * keymap — a longer secret could silently truncate). */
#define SECRET_PLAY_TAP_DELAY_MS 8

static uint16_t play_index;
static bool playing;

static void secret_play_work_handler(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(secret_play_work, secret_play_work_handler);

static void secret_play_work_handler(struct k_work *work) {
    if (play_index >= secret_buf.count) {
        playing = false;
        return;
    }

    struct secret_event *ev = &secret_buf.events[play_index++];
    raise_zmk_keycode_state_changed_from_encoded(ev->param, ev->pressed, k_uptime_get());

    k_work_schedule(&secret_play_work, K_MSEC(SECRET_PLAY_TAP_DELAY_MS));
}

void secret_play_cancel(void) {
    k_work_cancel_delayable(&secret_play_work);
    playing = false;
    play_index = 0;
}

static int on_secret_play_pressed(struct zmk_behavior_binding *binding,
                                   struct zmk_behavior_binding_event event) {
    if (playing || secret_buf.count == 0) {
        return ZMK_BEHAVIOR_OPAQUE;
    }

    playing = true;
    play_index = 0;
    k_work_schedule(&secret_play_work, K_NO_WAIT);

    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_secret_play_released(struct zmk_behavior_binding *binding,
                                    struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_secret_play_driver_api = {
    .binding_pressed = on_secret_play_pressed,
    .binding_released = on_secret_play_released,
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL,
                         CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_secret_play_driver_api);

#endif
