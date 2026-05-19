#ifndef SHT41_H
#define SHT41_H

#include <stdint.h>

#define SHT41_ADDR 0x44
#define SHT41_CMD_MEASURE_HIGH 0xFD

int sht41_read(float *temperature, float *humidity);

#endif
