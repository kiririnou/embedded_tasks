#ifndef SMA_H_
#define SMA_H_

#include <stdint.h>

#define CONFIG_SMA_SAMPLE_SIZE 10

typedef struct
{
    uint32_t avg;
    uint32_t sum;
    uint32_t size;
    uint32_t write_idx;
    uint32_t samples[CONFIG_SMA_SAMPLE_SIZE];
} sma_t;

uint32_t sma_sample(sma_t* sma, uint32_t value);

#endif /* SMA_H_ */
