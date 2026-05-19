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
#define I2C1_ISR     (*(volatile uint32_t *)(I2C1_BASE + 0x18))
#define I2C1_TXDR    (*(volatile uint32_t *)(I2C1_BASE + 0x28))
#define I2C1_RXDR    (*(volatile uint32_t *)(I2C1_BASE + 0x24))

void i2c_init(void)
{
	// Enable clocks
	    RCC_IOPENR  |= (1 << 1);
	    RCC_APB1ENR |= (1 << 21);

	    // PB8/PB9 alternate function, open-drain, pull-up
	    GPIOB_MODER  &= ~((3 << 16) | (3 << 18));
	    GPIOB_MODER  |=  ((2 << 16) | (2 << 18));
	    GPIOB_OTYPER |=  (1 << 8) | (1 << 9);
	    GPIOB_PUPDR  &= ~((3 << 16) | (3 << 18));
	    GPIOB_PUPDR  |=  ((1 << 16) | (1 << 18));
	    GPIOB_AFRH   &= ~((0xF << 0) | (0xF << 4));
	    GPIOB_AFRH   |=  ((4 << 0) | (4 << 4));

	    // Configure I2C1
	    I2C1_CR1     &= ~(1 << 0);
	    I2C1_TIMINGR  = 0x00503D58;
	    I2C1_CR1     |=  (1 << 0);
}

int i2c_write(uint8_t addr, uint8_t *data, uint8_t len)
{
	// Wait until I2C bus is free
	while(I2C1_ISR & (1 << 15)); // is this busy waiting?

	// set the address, length, write direction and START
	I2C1_CR2 = ((len << 16) | (addr << 1) | (0 << 10) | (1 << 13));

	// Send each byte
	for(int i = 0; i < len; i++)
	{
		// Wait for TX register to be empty (TXIS flag)
		while(!(I2C1_ISR & (1 << 1)));
		I2C1_TXDR = data[i];
	}

	// Wait for transfer complete (TC flag)
	while(!(I2C1_ISR & (1 << 6)));

	// Send STOP condition
	I2C1_CR2 |= (1 << 14);

	return 0;
}

int i2c_read(uint8_t addr, uint8_t *buf, uint8_t len)
{
	// Wait until I2C bus is free
	while(I2C1_ISR & (1 << 15));

	// set the address, length, read direction and START
	I2C1_CR2 = ((len << 16) | (addr << 1) | (1 << 10) | (1 << 13));

	// Read each byte
	for(int i = 0; i < len; i++)
	{
		// Wait for RXNE flag
		while(!(I2C1_ISR & (1 << 2)));
		buf[i] = I2C1_RXDR;
	}

	// Wait for transfer complete (TC flag)
	while(!(I2C1_ISR & (1 << 6)));

	// Send STOP condition
	I2C1_CR2 |= (1 << 14);

	return 0;
}
