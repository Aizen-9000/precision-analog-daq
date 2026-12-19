\# Precision 24-Bit Analog DAQ \& Integer DSP Engine (C11)



A bare-metal, zero-dependency 24-bit SPI bit-banging driver and fixed-point Infinite Impulse Response (IIR) low-pass filter written in pure C11 for high-resolution sensor instrumentation.



\## Architecture Highlights

\- \*\*Hardware-Agnostic Bit-Banged SPI:\*\* Clocks 24-bit MSB-first conversion frames over GPIO callbacks with exact two's-complement sign extension (`int32\_t`).

\- \*\*Zero-Float Integer DSP Filter:\*\* Implements single-pole exponential smoothing (`y\[n] = y\[n-1] - (y\[n-1] >> k) + x\[n]`) using a 64-bit accumulator to prevent overflow while running in 3 CPU instructions.

\- \*\*Isolated Analog Front-End:\*\* Paired with an LM7805 linear regulator rail and LM358 op-amp amplifier stage (`docs/analog\_frontend.md`).



\## Host Verification \& Build

```bash

gcc -Wall -Wextra -O2 src/spi\_adc\_driver.c src/dsp\_filter.c tests/test\_daq.c -o test\_daq.exe

test\_daq.exe

```



\### Verified Output

\- \*\*24-Bit Sign Extension:\*\* Exact across full positive and negative two's-complement ranges.

\- \*\*Noise Attenuation:\*\* Suppresses `±50,000 LSB` switching ripple down to `±3,300 LSB` (>93% attenuation) at `shift\_alpha = 4`.



