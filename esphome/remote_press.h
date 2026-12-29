#pragma once

#include "driver/gpio.h"
#include "esp_timer.h"

// Wiring (see remote_solder_points.png)
static const gpio_num_t PIN_COMMON = GPIO_NUM_18;  // point 1
static const gpio_num_t PIN_A_ON = GPIO_NUM_19;    // point 2
static const gpio_num_t PIN_A_OFF = GPIO_NUM_21;   // point 3
static const gpio_num_t PIN_C_COMMON = GPIO_NUM_22;  // point 6
static const gpio_num_t PIN_B_ON = GPIO_NUM_23;      // point 7
static const gpio_num_t PIN_B_OFF = GPIO_NUM_4;      // point 8

// The scan direction of the encoder chip is unknown.
// Flip this if the socket does not react.
static const bool REVERSE = false;

inline void remote_init() {
  for (gpio_num_t pin : {PIN_COMMON, PIN_A_ON, PIN_A_OFF, PIN_C_COMMON, PIN_B_ON, PIN_B_OFF}) {
    gpio_reset_pin(pin);
    gpio_set_level(pin, 1);  // open drain: 1 = released
    gpio_set_direction(pin, GPIO_MODE_INPUT_OUTPUT_OD);
    gpio_set_pull_mode(pin, GPIO_FLOATING);
  }
}

// Emulates a closed key: copies the scan signal from one matrix line to the other.
// Key matrix: A/B share PIN_COMMON, C/D share PIN_C_COMMON.
// A/C use the A lines, B/D use the B lines.
inline void remote_press(gpio_num_t key_pin, gpio_num_t common_pin = PIN_COMMON,
                         uint32_t duration_ms = 500) {
  const gpio_num_t in = REVERSE ? common_pin : key_pin;
  const gpio_num_t out = REVERSE ? key_pin : common_pin;
  const int64_t end = esp_timer_get_time() + duration_ms * 1000LL;

  while (esp_timer_get_time() < end) {
    gpio_set_level(out, gpio_get_level(in));
  }
  gpio_set_level(out, 1);
}
