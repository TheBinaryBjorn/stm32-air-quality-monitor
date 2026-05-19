/*
 * i2c.c
 *
 *  Created on: 19 May 2026
 *      Author: Daniel
 */

#include "i2c.h"

// RCC - Reset & Clock Control
#define RCC_BASE 0x40021000UL
#define RCC_IOPENR (*(volatile uint32_t *)(RCC_BASE + 0x2C))
#define RCC_APB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x38))

// GPIOB - General Purpose Input Output (I/O)
#define GPIOB_BASE 0x50000400UL
#define GPIOB_MODER (*(volatile uint32_t *)(GPIOB_BASE + 0x00))
#define GPIOB_OTYPER (*(volatile uint32_t *)(GPIOB_BASE + 0x04))
#define GPIOB_PUPDR (*(volatile uint32_t *)(GPIOB_BASE + 0x0C))
#define GPIOB_AFRL (*(volatile uint32_t *)(GPIOB_BASE + 0x20))
#define GPIOB_AFRH (*(volatile uint32_t *)(GPIOB_BASE + 0x24))

// I2C1
#define I2C1_BASE 0x40005400UL
#define I2C1_CR1 (*(volatile uint32_t *)(I2C1_BASE + 0x00))
#define I2C1_CR2 (*(volatile uint32_t *)(I2C1_BASE + 0x04))
#define I2C1_TIMINGR (*(volatile uint32_t *)(I2C1_BASE + 0x10))

void i2c_init(void)
{
    // Enable GPIOB Clock
    RCC_IOPENR |= (1 << 1);

    // Enable I2C1EN Clock
    RCC_APB1ENR |= (1 << 21);

    // Set PB8 and PB9 to alternative function mode (MODER = 10)
    GPIOB_MODER &= ~((3 << 16) | (3 << 18));
    GPIOB_MODER |= ((2 << 16) | (2 << 18));

    // Set open drain (OTYPER bit 8 and 9)
    GPIOB_OTYPER |= (1 << 8) | (1 << 9);

    // Enable Internal Pull-Ups (PUPDR = 01)
    GPIOB_PUPDR &= ~((3 << 16) | (3 << 18));
    GPIOB_PUPDR |= (1 << 16) | (1 << 18);

    // Set AF4 for PB8 and PB9 in AFRH (bits 3:0 for PB8, bits 7:4 for PB9)
    GPIOB_AFRH &= ~((0xF << 0) | (0xF << 4));
    GPIOB_AFRH |= ((4 << 0) | (4 << 4));

    // Make sure I2C1 is disabled before configuration
    I2C1_CR1 &= ~(1 << 0);

    // Set timing for 100kHz standard mode at 16MHz HSI clock
    I2C1_TIMINGR = 0x00503D58;

    // Enable I2C1
    I2C1_CR1 |= (1 << 0);
}
