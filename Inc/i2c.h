/*
 * i2c.h
 *
 *  Created on: 19 May 2026
 *      Author: Daniel
 */
#ifndef I2C_H
#define I2C_H

#include <stdint.h>

void i2c_init(void);
int i2c_write(uint8_t addr, uint8_t *data, uint8_t len);
int i2c_read(uint8_t addr, uint8_t *buf, uint8_t len);

#endif
