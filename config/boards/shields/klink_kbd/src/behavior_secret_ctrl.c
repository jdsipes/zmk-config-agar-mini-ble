#define DT_DRV_COMPAT zmk_behavior_secret_ctrl

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <dt-bindings/zmk/secret.h>

#include "secret_store.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct secret_buffer secret_buf;
static bool secret_recording;
static bool secret_overflow;

void secret_capture_event(uint32_t param, bool pressed) {
    if (!secret_recording) {
        return;
    }
    if (secret_buf.count >= SECRET_MAX_EVENTS) {
        if (!secret_overflow) {
            LOG_WRN("secret: buffer full (max %d events, ~%d chars); commit will be rejected",
                    SECRET_MAX_EVENTS, SECRET_MAX_EVENTS / 2);
            secret_overflow = true;
        }
        return;
    }
    secret_buf.events[secret_buf.count].param = param;
    secret_buf.events[secret_buf.count].pressed = pressed;
    secret_buf.count++;
}

static int secret_settings_set(const char *name, size_t len, settings_read_cb read_cb, void *cb_arg) {
    const char *next;

    if (settings_name_steq(name, "data", &next) && !next) {
        if (len > sizeof(secret_buf)) {
            return -EINVAL;
        }
        return read_cb(cb_arg, &secret_buf, len);
    }

    return -ENOENT;
}

SETTINGS_STATIC_HANDLER_DEFINE(secret, "secret", NULL, secret_settings_set, NULL, NULL);

static int on_secret_ctrl_pressed(struct zmk_behavior_binding *binding,
                                   struct zmk_behavior_binding_event event) {
    switch (binding->param1) {
    case SECRET_CMD_START:
        secret_play_cancel();
        secret_buf.count = 0;
        secret_recording = true;
        secret_overflow = false;
        LOG_INF("secret recording started");
        break;

    case SECRET_CMD_COMMIT:
        secret_recording = false;
        if (secret_overflow) {
            secret_overflow = false;
            secret_buf.count = 0;
            LOG_ERR("secret: buffer overflowed; not saved — use a shorter secret (max ~%d chars)",
                    SECRET_MAX_EVENTS / 2);
            break;
        }
        {
            int ret = settings_save_one("secret/data", &secret_buf, sizeof(secret_buf));
            if (ret < 0) {
                LOG_ERR("secret: NVS write failed (err %d); secret not saved", ret);
            } else {
                LOG_INF("secret recorded (%d events)", secret_buf.count);
            }
        }
        break;

    case SECRET_CMD_CANCEL:
        secret_recording = false;
        secret_overflow = false;
        secret_buf.count = 0;
        LOG_INF("secret recording cancelled");
        break;

    default:
        break;
    }

    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_secret_ctrl_released(struct zmk_behavior_binding *binding,
                                    struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_secret_ctrl_driver_api = {
    .binding_pressed = on_secret_ctrl_pressed,
    .binding_released = on_secret_ctrl_released,
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL,
                         CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_secret_ctrl_driver_api);

#endif
