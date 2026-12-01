// Blinky for STM32F103C8 "Blue Pill": toggles the onboard LED on PC13 (active low).
#include <rcc/rcc.h>
#include <gpio/gpio.h>

int main() {
	rcc_init();  // 72MHz from 8MHz HSE + PLL

	rcc::enable(RCC, rcc::GPIOC);

	auto led = GPIOC[13];
	led.set_mode(decltype(led)::Output);

	while(true) {
		led.toggle();

		// Crude busy-wait, ~0.5s at 72MHz.
		for(volatile uint32_t i = 0; i < 4000000; i++);
	}
}
