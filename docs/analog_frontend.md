\# Analog Power Isolation \& Sensor Front-End Schematic



\## 1. Ultra-Low-Noise 5V Linear Rail (LM7805)

Isolates the precision analog sensor stage from 12V stepper motor switching noise.



```text

&#x20; \[12V 2A DC Input]

&#x20;    (+) ────┬───────────────\[ IN   LM7805   OUT ]───┬─────── (+) Clean 5.0V Analog Rail

&#x20;            │                       │               │

&#x20;           === 100µF               GND             === 10µF + 0.1µF (Ceramic Bypass)

&#x20;            │                       │               │

&#x20;    (-) ────┴───────────────────────┴───────────────┴─────── Star Analog GND

```



\## 2. High-Gain Sensor Amplifier Stage (LM358 Op-Amp)

Converts small sensor/photodiode voltage changes into a buffered `0V–3.3V` signal for the ADC.



```text

&#x20;                       ┌──────\[ 100kΩ Feedback Resistor ]──────┐

&#x20;                       │                                       │

&#x20; \[Sensor Input] ──\[10kΩ]──┬─── (-) Pin 2                       │

&#x20;                          │        ┌──────────┐                │

&#x20; \[10kΩ Trim Pot] ─────────┼─── (+) Pin 3  LM358 ├─── Pin 1 ────┴──> To 24-Bit ADC Input

&#x20; (Zero-Offset Null)       │        └──────────┘

&#x20;                          │        Pin 8: +5V Clean Rail

&#x20;                          │        Pin 4: Star Analog GND

```



\## Key Analog Layout Rules

\- \*\*Star Grounding:\*\* Keep analog sensor ground separate from high-current motor ground, joining them at a single physical point near the power supply.

\- \*\*Local Decoupling:\*\* Place a `0.1µF` ceramic capacitor directly across `Pin 8` and `Pin 4` of the LM358 to suppress high-frequency oscillation.



