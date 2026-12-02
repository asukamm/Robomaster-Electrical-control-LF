#include "main.h"
#include "homework_logic.h"
#include "mx_gpio_default.h"
#include "mx_usart3.h"
#include "stm32c5xx_hal.h"
#include <stddef.h>

enum { RX_CAPACITY = 64 };

static hal_uart_handle_t *uart3;
static uint8_t rx_byte;
static volatile uint8_t rx_queue[RX_CAPACITY];
static volatile uint32_t rx_head;
static volatile uint32_t rx_tail;
static volatile uint32_t rx_dropped;
static volatile uint32_t echo_failures;
static volatile uint32_t last_press_tick;
static volatile uint32_t press_edges;

static void set_led(bool on)
{
    HAL_GPIO_WritePin(HAL_GPIOC, HAL_GPIO_PIN_0,
                      on ? HAL_GPIO_PIN_RESET : HAL_GPIO_PIN_SET);
}

static bool read_key(void)
{
    return HAL_GPIO_ReadPin(HAL_GPIOA, HAL_GPIO_PIN_15) == HAL_GPIO_PIN_RESET;
}

static void key_edge(hal_exti_handle_t *exti, hal_exti_trigger_t edge)
{
    (void)exti;
    if (((uint32_t)edge & (uint32_t)HAL_EXTI_TRIGGER_FALLING) != 0U) {
        last_press_tick = HAL_GetTick();
        press_edges++;
    }
}

void HAL_UART_RxCpltCallback(hal_uart_handle_t *uart, uint32_t size,
                            hal_uart_rx_event_types_t event)
{
    (void)event;
    if (uart != uart3) {
        return;
    }
    if (size == 1U) {
        const uint32_t next = (rx_head + 1U) % RX_CAPACITY;
        if (next != rx_tail) {
            rx_queue[rx_head] = rx_byte;
            rx_head = next;
        } else {
            rx_dropped++;
        }
    }
    (void)HAL_UART_Receive_IT(uart, &rx_byte, 1U);
}

int main(void)
{
    if (mx_system_init() != SYSTEM_OK) {
        return -1;
    }
    set_led(true);

    hal_exti_handle_t *key_exti = mx_gpio_default_exti15_gethandle();
    const hal_exti_config_t key_config = {
        .trigger = HAL_EXTI_TRIGGER_FALLING,
        .gpio_port = HAL_EXTI_GPIOA,
    };
    if (HAL_EXTI_Disable(key_exti) != HAL_OK ||
        HAL_EXTI_SetConfig(key_exti, &key_config) != HAL_OK ||
        HAL_EXTI_RegisterTriggerCallback(key_exti, key_edge) != HAL_OK) {
        return -2;
    }
    HAL_EXTI_ClearPending(key_exti, HAL_EXTI_TRIGGER_RISING_FALLING);
    if (HAL_EXTI_Enable(key_exti, HAL_EXTI_MODE_INTERRUPT) != HAL_OK) {
        return -2;
    }
    uart3 = mx_usart3_uart_gethandle();
    if (uart3 == NULL || HAL_UART_Receive_IT(uart3, &rx_byte, 1U) != HAL_OK) {
        return -3;
    }

    const bool pressed_at_boot = read_key();
    homework_key_t key = {HAL_GetTick(), pressed_at_boot, pressed_at_boot};
    uint32_t seen_edges = 0U;
    bool debounce_active = pressed_at_boot;

    while (1) {
        const uint32_t edges = press_edges;
        if (edges != seen_edges) {
            seen_edges = edges;
            debounce_active = true;
            key.changed_at = last_press_tick;
        }
        if (debounce_active) {
            const bool pressed = read_key();
            const uint32_t now = HAL_GetTick();
            if (homework_key_sample(&key, pressed, now)) {
                set_led(false);
            }
            if (!pressed && !key.stable_pressed &&
                (uint32_t)(now - key.changed_at) >= HOMEWORK_DEBOUNCE_MS) {
                debounce_active = false;
            }
        }

        if (rx_head != rx_tail) {
            uint8_t byte = rx_queue[rx_tail];
            rx_tail = (rx_tail + 1U) % RX_CAPACITY;
            bool on;
            if (homework_led_command(byte, &on)) {
                set_led(on);
            }
            if (HAL_UART_Transmit(uart3, &byte, 1U, 20U) != HAL_OK) {
                echo_failures++;
            }
        }
        if (HAL_UART_GetRxState(uart3) == HAL_UART_RX_STATE_IDLE) {
            HAL_CORTEX_NVIC_DisableIRQ(USART3_IRQn);
            if (HAL_UART_GetRxState(uart3) == HAL_UART_RX_STATE_IDLE) {
                (void)HAL_UART_Receive_IT(uart3, &rx_byte, 1U);
            }
            HAL_CORTEX_NVIC_EnableIRQ(USART3_IRQn);
        }
    }
}
