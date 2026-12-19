#include "spi_adc_driver.h"

// Helper clamp placed at the top so the compiler sees its signature before iir_filter_update
static inline int32_t raw_24_clamp(int32_t val) {
    if (val >  8388607) return  8388607;
    if (val < -8388608) return -8388608;
    return val;
}

void iir_filter_init(IIR_Filter_t *f, uint8_t shift_alpha) {
    f->accumulator = 0;
    f->shift_alpha = (shift_alpha > 16) ? 16 : shift_alpha;
    f->initialized = false;
}

/*
 * Single-pole IIR Low-Pass Filter using pure integer bit-shifts.
 * Effective alpha = 1 / (2^shift_alpha).
 */
int32_t iir_filter_update(IIR_Filter_t *f, int32_t raw_sample) {
    int32_t clamped = raw_24_clamp(raw_sample);

    if (!f->initialized) {
        f->accumulator = (int64_t)clamped << f->shift_alpha;
        f->initialized = true;
        return clamped;
    }

    // y_acc[n] = y_acc[n-1] - (y_acc[n-1] >> k) + x[n]
    f->accumulator = f->accumulator - (f->accumulator >> f->shift_alpha) + (int64_t)clamped;

    return (int32_t)(f->accumulator >> f->shift_alpha);
}