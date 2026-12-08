/*
 * &caps_off: turns Caps Lock off if the host says it is on, never on.
 *
 * A plain &kp CAPS toggles, so one accidental press on the SYSTEM layer leaves the keyboard
 * shouting with no way back on a board whose Program key is not working. This sends the Caps
 * Lock key only while the host's Caps Lock indicator is lit.
 *
 * SPDX-License-Identifier: MIT
 */
#define DT_DRV_COMPAT zmk_behavior_caps_off

#include <zephyr/device.h>
#include <drivers/behavior.h>
#include <zephyr/logging/log.h>

#include <zmk/behavior.h>
#include <zmk/hid_indicators.h>
#include <zmk/events/keycode_state_changed.h>
#include <dt-bindings/zmk/keys.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#define HID_LED_CAPS_LOCK BIT(1)

static bool sending;

static int on_pressed(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    if (!(zmk_hid_indicators_get_current_profile() & HID_LED_CAPS_LOCK)) {
        LOG_DBG("Caps Lock is off, nothing to do");
        return ZMK_BEHAVIOR_OPAQUE;
    }
    sending = true;
    return raise_zmk_keycode_state_changed_from_encoded(CAPS, true, event.timestamp);
}

static int on_released(struct zmk_behavior_binding *binding,
                       struct zmk_behavior_binding_event event) {
    if (!sending) {
        return ZMK_BEHAVIOR_OPAQUE;
    }
    sending = false;
    return raise_zmk_keycode_state_changed_from_encoded(CAPS, false, event.timestamp);
}

static const struct behavior_driver_api caps_off_api = {
    .binding_pressed = on_pressed,
    .binding_released = on_released,
};

#define CAPS_OFF_INST(n)                                                                           \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, NULL, POST_KERNEL,                                \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &caps_off_api);

DT_INST_FOREACH_STATUS_OKAY(CAPS_OFF_INST)
