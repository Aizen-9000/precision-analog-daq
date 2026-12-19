#include "spi_adc_driver.h"

/*
 * Clocks out 24 bits MSB-first over bit-banged SPI (Mode 1: sample on falling SCLK edge)
 * and performs two's-complement sign extension from 24-bit to 32-bit signed integer.
 */
int32_t adc_read_24bit_signed(const BitBangSPI_HAL_t *hal) {
    uint32_t raw_24 = 0;

    // 1. Assert Chip Select (Active LOW) to frame conversion word
    hal->set_cs(false);
    hal->delay_us(2);

    // 2. Clock 24 data bits MSB-first
    for (uint8_t bit = 0; bit < 24; bit++) {
        hal->set_sclk(true);
        hal->delay_us(1);

        raw_24 <<= 1;
        if (hal->read_miso()) {
            raw_24 |= 1U;
        }

        hal->set_sclk(false);
        hal->delay_us(1);
    }

    // 3. De-assert Chip Select (HIGH) to enter low-noise idle state
    hal->set_cs(true);

    // 4. Sign-extend 24-bit two's-complement value (bit 23 is sign bit) to int32_t
    if (raw_24 & 0x00800000U) {
        raw_24 |= 0xFF000000U;
    }

    return (int32_t)raw_24;
}
