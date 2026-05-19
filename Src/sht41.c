/*
 * sht41.c
 *
 *  Created on: 19 May 2026
 *      Author: Daniel
 */

#include "i2c.h"
#include "sht41.h"
#include "utils.h"

int sht41_read(float *temperature, float *humidity)
{
	uint8_t cmd = SHT41_CMD_MEASURE_HIGH;
	uint8_t buf[6];

	// send measure command
	i2c_write(SHT41_ADDR, &cmd, 1);

	// wait for measurement
	delay(80000);

	// Read 6 bytes: temp MSB, temp LSB, CRC, hum MSB, hum LSB, CRC
	i2c_read(SHT41_ADDR, buf, 6);

	// Convert raw bytes to temperature and humidity
	uint16_t t_raw = (buf[0] << 8) | buf[1];
	uint16_t h_raw = (buf[3] << 8) | buf[4];

	// 4.6 Conversion of Signal Output formulas according to SHT4x datasheet
	*temperature = -45.0f + 175.0f * ((float)t_raw / 65535.0f);
	*humidity = 0.0f + 125.0f * ((float)h_raw / 65535.0f);

	return 0;
}

