#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../src/spi_adc_driver.h"

// Virtual SPI Shift Register Simulation State
static uint32_t sim_tx_word = 0;
static uint8_t  sim_bit_pos = 0;
static bool     sim_cs_high = true;

static void sim_set_cs(bool high) {
    sim_cs_high = high;
    if (!high) sim_bit_pos = 24;
}

static void sim_set_sclk(bool high) {
    if (high && !sim_cs_high && sim_bit_pos > 0) {
        sim_bit_pos--;
    }
}

static bool sim_read_miso(void) {
    return ((sim_tx_word >> sim_bit_pos) & 1U) != 0;
}

static void sim_delay_us(uint32_t us) {
    (void)us;
}

int main(void) {
    BitBangSPI_HAL_t sim_hal = {
        .set_cs    = sim_set_cs,
        .set_sclk  = sim_set_sclk,
        .read_miso = sim_read_miso,
        .delay_us  = sim_delay_us
    };

    printf("Testing 24-bit Bit-Banged SPI Driver & Integer DSP Filter...\n");

    // 1. Verify positive 24-bit read (+1,000,000 == 0x0F4240)
    sim_tx_word = 0x0F4240U;
    int32_t pos_val = adc_read_24bit_signed(&sim_hal);
    assert(pos_val == 1000000);

    // 2. Verify negative 24-bit two's-complement sign extension (-500,000 == 0xF85EE0)
    sim_tx_word = 0xF85EE0U;
    int32_t neg_val = adc_read_24bit_signed(&sim_hal);
    assert(neg_val == -500000);
    printf("[PASS] 24-bit SPI bit-banging & two's-complement sign extension exact (%d, %d).\n",
           pos_val, neg_val);

    // 3. Verify IIR DSP Filter attenuates +/- 50,000 LSB switching noise by >85%
    IIR_Filter_t filter;
    iir_filter_init(&filter, 4); // alpha = 1/16

    int32_t clean_dc = 1000000;
    int32_t max_filtered_ripple = 0;

    for (int i = 0; i < 200; i++) {
        int32_t noise = (i % 2 == 0) ? 50000 : -50000;
        sim_tx_word = (uint32_t)(clean_dc + noise) & 0x00FFFFFFU;

        int32_t sample   = adc_read_24bit_signed(&sim_hal);
        int32_t filtered = iir_filter_update(&filter, sample);

        if (i > 50) { // After filter settling
            int32_t err = abs(filtered - clean_dc);
            if (err > max_filtered_ripple) max_filtered_ripple = err;
        }
    }

    assert(max_filtered_ripple < 4000); // >92% noise reduction
    printf("[PASS] Integer IIR DSP Filter crushed +/-50,000 LSB noise down to +/-%d LSB.\n",
           max_filtered_ripple);

    return EXIT_SUCCESS;
}
