#include <stm32f446xx.h>
#include <stdint.h>

void gpio_input_button_init(void);
uint32_t check_button_pressed_and_control_led(void);
