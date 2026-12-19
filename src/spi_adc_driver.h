#ifndef SPI_ADC_DRIVER_H
#define SPI_ADC_DRIVER_H

#include <stdint.h>
#include <stdbool.h>

/*
 * Hardware Abstraction Callbacks for Bit-Banged 3-Wire SPI (CS, SCLK, MISO)
 * Allows identical driver execution on bare-metal silicon and host test benches.
 */
typedef struct {
    void (*set_cs)(bool high);
    void (*set_sclk)(bool high);
    bool (*read_miso)(void);
    void (*delay_us)(uint32_t us);
} BitBangSPI_HAL_t;

/*
 * Cascaded Fixed-Point IIR Low-Pass Filter State (Q16.16)
 * Strips high-frequency switching noise without floating-point math.
 */
typedef struct {
    int64_t accumulator;      // 64-bit internal state prevents overflow on 24-bit samples
    uint8_t shift_alpha;      // Smoothing factor: alpha = 1 / (2^shift_alpha)
    bool    initialized;
} IIR_Filter_t;

int32_t adc_read_24bit_signed(const BitBangSPI_HAL_t *hal);
void    iir_filter_init(IIR_Filter_t *f, uint8_t shift_alpha);
int32_t iir_filter_update(IIR_Filter_t *f, int32_t raw_sample);

#endif // SPI_ADC_DRIVER_H
