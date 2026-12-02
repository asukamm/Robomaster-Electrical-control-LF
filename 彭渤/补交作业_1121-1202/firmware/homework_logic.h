#ifndef HOMEWORK_LOGIC_H
#define HOMEWORK_LOGIC_H

#include <stdbool.h>
#include <stdint.h>

enum { HOMEWORK_DEBOUNCE_MS = 30 };

typedef struct {
    uint32_t changed_at;
    bool stable_pressed;
    bool sample_pressed;
} homework_key_t;

bool homework_key_sample(homework_key_t *key, bool pressed, uint32_t now);
bool homework_led_command(uint8_t byte, bool *on);

#endif
