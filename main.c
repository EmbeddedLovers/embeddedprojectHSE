#include "stm32f4xx.h"

void GPIO_Config(void) {
    // Enable GPIOA clock
    RCC->AHB1ENR |= (1UL << 0);
    // Enable GPIOD clock
    RCC->AHB1ENR |= (1UL << 3);

    // Clear mode bits for PD12
    GPIOD->MODER &= ~(3UL << (12 * 2));
    // Set PD12 as Output
    GPIOD->MODER |= (1UL << (12 * 2));

    // Set PA0 as Input (clearing bits sets mode 00)
    GPIOA->MODER &= ~(3UL << (0 * 2));

    // Clear pull-up/pull-down bits for PA0
    GPIOA->PUPDR &= ~(3UL << (0 * 2));
    // Enable Pull-down resistor for PA0
    GPIOA->PUPDR |= (2UL << (0 * 2));
}

int main(void) {
    GPIO_Config(); // Initialize configuration

    while (1) {
        // Check if PA0 input is High
        if (GPIOA->IDR & (1UL << 0)) {
            // Turn PD12 ON (Set bit)
            GPIOD->ODR |= (1UL << 12);
        } else {
            // Turn PD12 OFF (Clear bit)
            GPIOD->ODR &= ~(1UL << 12);
        }

        // Simple delay
        for (volatile int i = 0; i < 50000; i++);
    }
}
