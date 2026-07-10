#include <stdint.h>
#include "fsl_common.h"
#include "clock_config.h"
#include "board.h"
#include "led.h"
#include "fsl_debug_console.h"

void LED_RED_INIT(void) {
	gpio_pin_config_t led_config = {
			kGPIO_DigitalOutput, 0,
	};
							 
	GPIO_PinInit(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PORT, BOARD_LED_RED_GPIO_PIN, &led_config);
}

void LED_RED_ON(void) {
	GPIO_ClearPinsOutput(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PORT, 1U << BOARD_LED_RED_GPIO_PIN);
}

void LED_RED_OFF(void) {
	GPIO_SetPinsOutput(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PORT, 1U << BOARD_LED_RED_GPIO_PIN);
}
    
void LED_RED_TOGGLE(void) {
	GPIO_TogglePinsOutput(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PORT, 1U << BOARD_LED_RED_GPIO_PIN);
}

void LED_GREEN_INIT(void) {
	gpio_pin_config_t led_config = {
			kGPIO_DigitalOutput, 0,
	};
							 
	GPIO_PinInit(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PORT, BOARD_LED_GREEN_GPIO_PIN, &led_config);
}

void LED_GREEN_ON(void) {
	GPIO_ClearPinsOutput(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PORT, 1U << BOARD_LED_GREEN_GPIO_PIN);
}

void LED_GREEN_OFF(void) {
	GPIO_SetPinsOutput(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PORT, 1U << BOARD_LED_GREEN_GPIO_PIN);
}
    
void LED_GREEN_TOGGLE(void) {
	GPIO_TogglePinsOutput(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PORT, 1U << BOARD_LED_GREEN_GPIO_PIN);
}

void LED_BLUE_INIT(void) {
	gpio_pin_config_t led_config = {
			kGPIO_DigitalOutput, 0,
	};
							 
	GPIO_PinInit(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PORT, BOARD_LED_BLUE_GPIO_PIN, &led_config);
}

void LED_BLUE_ON(void) {
	GPIO_ClearPinsOutput(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PORT, 1U << BOARD_LED_BLUE_GPIO_PIN);
}

void LED_BLUE_OFF(void) {
	GPIO_SetPinsOutput(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PORT, 1U << BOARD_LED_BLUE_GPIO_PIN);
}
    
void LED_BLUE_TOGGLE(void) {
	GPIO_TogglePinsOutput(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PORT, 1U << BOARD_LED_BLUE_GPIO_PIN);
}
