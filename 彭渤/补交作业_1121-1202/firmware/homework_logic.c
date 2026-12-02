#include "homework_logic.h"

bool homework_key_sample(homework_key_t *key, bool pressed, uint32_t now)
{
    if (pressed != key->sample_pressed) {
        key->sample_pressed = pressed;
        key->changed_at = now;
    }
    if (pressed == key->stable_pressed ||
        (uint32_t)(now - key->changed_at) < HOMEWORK_DEBOUNCE_MS) {
        return false;
    }
    key->stable_pressed = pressed;
    return pressed;
}

bool homework_led_command(uint8_t byte, bool *on)
{
    if (byte != '1' && byte != '0') {
        return false;
    }
    *on = byte == '1';
    return true;
}
