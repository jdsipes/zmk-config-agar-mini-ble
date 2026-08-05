#define DT_DRV_COMPAT zmk_behavior_secret_key

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include "secret_store.h"

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

/* Captures the key into the in-progress recording instead of emitting an
 * HID report — while recording, these keystrokes never reach the host. */

static int on_secret_key_pressed(struct zmk_behavior_binding *binding,
                                  struct zmk_behavior_binding_event event) {
    secret_capture_event(binding->param1, true);
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_secret_key_released(struct zmk_behavior_binding *binding,
                                   struct zmk_behavior_binding_event event) {
    secret_capture_event(binding->param1, false);
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_secret_key_driver_api = {
    .binding_pressed = on_secret_key_pressed,
    .binding_released = on_secret_key_released,
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL,
                         CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_secret_key_driver_api);

#endif
