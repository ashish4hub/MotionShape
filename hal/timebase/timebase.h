#ifndef TIME_BASE_H
#define TIME_BASE_H

#include <stdint.h>

void timebase_init(void);
uint32_t timebase_get_ms(void);
uint8_t nb_wait_ms(uint32_t *prv_time, uint32_t delay);

#endif