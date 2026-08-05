#pragma once

/* Params for &secret_ctrl, shared between the keymap (devicetree) and
 * behavior_secret_ctrl.c so both sides agree on the same integers. */
#define SECRET_CMD_START 0
#define SECRET_CMD_COMMIT 1
#define SECRET_CMD_CANCEL 2
