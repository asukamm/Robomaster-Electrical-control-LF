#include "homework_logic.h"

#include <assert.h>

int main(void)
{
    homework_key_t key = {0U, false, false};
    assert(!homework_key_sample(&key, true, 1U));
    assert(!homework_key_sample(&key, false, 4U));
    assert(!homework_key_sample(&key, true, 6U));
    assert(!homework_key_sample(&key, true, 35U));
    assert(homework_key_sample(&key, true, 36U));
    assert(!homework_key_sample(&key, true, 400U));
    assert(!homework_key_sample(&key, false, 401U));
    assert(!homework_key_sample(&key, false, 431U));
    assert(!key.stable_pressed);
    assert(!homework_key_sample(&key, true, 450U));
    assert(homework_key_sample(&key, true, 480U));

    homework_key_t wrap = {0U, false, false};
    assert(!homework_key_sample(&wrap, true, UINT32_MAX - 10U));
    assert(homework_key_sample(&wrap, true, 19U));

    bool on = false;
    assert(homework_led_command('1', &on) && on);
    assert(!homework_led_command('X', &on) && on);
    assert(!homework_led_command('\r', &on) && on);
    assert(homework_led_command('0', &on) && !on);
    return 0;
}
