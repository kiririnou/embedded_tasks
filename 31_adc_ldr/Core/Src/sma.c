#include "sma.h"

uint32_t sma_sample(sma_t* sma, uint32_t value)
{
    if (sma->size == CONFIG_SMA_SAMPLE_SIZE)
        sma->sum -= sma->samples[sma->write_idx];
    else
        sma->size++;

    sma->samples[sma->write_idx] = value;
    sma->sum += value;
    sma->write_idx = (sma->write_idx + 1) % CONFIG_SMA_SAMPLE_SIZE;
    sma->avg = (uint32_t)(sma->sum / sma->size);

    return sma->avg;
}
