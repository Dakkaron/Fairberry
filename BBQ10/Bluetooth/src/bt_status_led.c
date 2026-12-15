/*
 * Copyright (c) 2026 sookigom-co
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zmk/ble.h>
#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>

#include <bbq10_ble/bt_status_led.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

enum led_color {
    LED_RED,
    LED_GREEN,
    LED_BLUE,
    LED_COLOR_COUNT,
};

#define BLINK_ON_MS 150
#define BLINK_GAP_MS 250
#define LONG_ON_MS 800

static const struct gpio_dt_spec leds[LED_COLOR_COUNT] = {
    [LED_RED] = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios),
    [LED_GREEN] = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios),
    [LED_BLUE] = GPIO_DT_SPEC_GET(DT_ALIAS(led2), gpios),
};

struct blink_pattern {
    enum led_color color;
    uint8_t count;
    uint16_t on_ms;
};

static struct k_spinlock lock;
static struct blink_pattern pattern;
static uint8_t step;

static struct blink_pattern last_shown;
static bool has_last_shown;

static void blink_step(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(blink_work, blink_step);

static void leds_off(void) {
    for (int i = 0; i < LED_COLOR_COUNT; i++) {
        gpio_pin_set_dt(&leds[i], 0);
    }
}

/* Advances the blink sequence by one on or off phase. */
static void blink_step(struct k_work *work) {
    k_spinlock_key_t key = k_spin_lock(&lock);
    struct blink_pattern current = pattern;
    uint8_t current_step = step++;
    k_spin_unlock(&lock, key);

    leds_off();

    if (current_step >= current.count * 2) {
        return;
    }

    if (current_step % 2 == 0) {
        gpio_pin_set_dt(&leds[current.color], 1);
        k_work_schedule(&blink_work, K_MSEC(current.on_ms));
    } else {
        k_work_schedule(&blink_work, K_MSEC(BLINK_GAP_MS));
    }
}

static void play(struct blink_pattern next) {
    k_spinlock_key_t key = k_spin_lock(&lock);
    pattern = next;
    step = 0;
    last_shown = next;
    has_last_shown = true;
    k_spin_unlock(&lock, key);

    k_work_reschedule(&blink_work, K_NO_WAIT);
}

static struct blink_pattern profile_status(void) {
    enum led_color color = LED_RED;
    if (zmk_ble_active_profile_is_connected()) {
        color = LED_BLUE;
    } else if (zmk_ble_active_profile_is_open()) {
        color = LED_GREEN;
    }

    return (struct blink_pattern){
        .color = color, .count = zmk_ble_active_profile_index() + 1, .on_ms = BLINK_ON_MS};
}

static struct blink_pattern current_status(void) {
    if (zmk_endpoint_get_selected().transport == ZMK_TRANSPORT_USB) {
        return (struct blink_pattern){.color = LED_GREEN, .count = 1, .on_ms = LONG_ON_MS};
    }

    return profile_status();
}

void bbq10_bt_status_show(void) { play(current_status()); }

static int bt_status_led_listener(const zmk_event_t *eh) {
    struct blink_pattern next =
        as_zmk_ble_active_profile_changed(eh) != NULL ? profile_status() : current_status();

    k_spinlock_key_t key = k_spin_lock(&lock);
    bool unchanged = has_last_shown && last_shown.color == next.color &&
                     last_shown.count == next.count && last_shown.on_ms == next.on_ms;
    k_spin_unlock(&lock, key);

    if (!unchanged) {
        play(next);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(bbq10_bt_status_led, bt_status_led_listener);
ZMK_SUBSCRIPTION(bbq10_bt_status_led, zmk_ble_active_profile_changed);
ZMK_SUBSCRIPTION(bbq10_bt_status_led, zmk_endpoint_changed);

static int bt_status_led_init(void) {
    for (int i = 0; i < LED_COLOR_COUNT; i++) {
        if (!gpio_is_ready_dt(&leds[i])) {
            LOG_ERR("Status LED %d GPIO is not ready", i);
            return -ENODEV;
        }

        int err = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
        if (err) {
            LOG_ERR("Failed to configure status LED %d (%d)", i, err);
            return err;
        }
    }

    return 0;
}

SYS_INIT(bt_status_led_init, APPLICATION, 0);
