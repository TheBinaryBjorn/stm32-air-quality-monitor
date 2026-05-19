/*
 * utils.c
 *
 *  Created on: 19 May 2026
 *      Author: Daniel
 */

#include "utils.h"

void delay(volatile uint32_t count)
{
	while(count--);
}
