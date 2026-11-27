# Bench Log

## 2026-11-27: Session 1, component checks and AC source characterization

### Equipment
- Multimeter: AstroAI TRMS 4000-count (auto-ranging, true RMS)
- Reference meter: P3 Kill A Watt P4400
- AC-AC adapter: Jameco ReliaPro ACU090100 (120 VAC in / 9 VAC 1 A out, UL Class 2)

### Component measurements
| Item | Nominal | Measured | Notes |
|---|---|---|---|
| AC-AC adapter, no load | 9 VAC | 10.18 VAC | Measured at breadboard barrel jack. Output above nameplate is expected when unloaded. |
| Adapter signal pins | — | Blue row ↔ Green row | Center pin + sleeve. Red row = jack switch pin, leave unconnected (reads ~2.25 V phantom, floating). |
| Mains voltage (Kill A Watt) | 120 VAC | 117.2 VAC | Same session as adapter reading |
| Grid frequency (Kill A Watt) | 60 Hz | 60.0 Hz | |
| Transformer ratio (mains ÷ adapter) | ~13.3 (nameplate) | 11.51 | Voltage channel calibration factor. Lower than nameplate because the adapter is unloaded. |
| Burden resistor | 150 Ω | *pending* | Subtract meter lead resistance |
| Bias resistor R1 | 10 kΩ | *pending* | Pick the closest-matched pair |
| Bias resistor R2 | 10 kΩ | *pending* | |
| Divider resistor (top) | 100 kΩ | *pending* | |
| Divider resistor (bottom) | 10 kΩ | *pending* | |
| Protection resistors (×2) | 1 kΩ | *pending* | |
| Meter lead resistance | ~0.2 Ω | *pending* | Probes shorted together |
| CT label | 100A : 50mA | *pending* | |
| CT secondary resistance (Tip–Sleeve) | — | *pending* | Finite = winding intact |
| Arduino 5V pin (USB powered) | 5.00 V | *pending* | ADC reference. Record which USB port is used. |
| Bias midpoint (DMM) | 2.50 V | *pending* | |

### Adapter self-consumption (adapter plugged into Kill A Watt, output unloaded)
| Quantity | Value | Notes |
|---|---|---|
| Real power P | 1.2 W | Core loss |
| Apparent power S | ~4.5 VA | Read through display glare |
| Current | ~0.04 A | S ÷ V = 4.5 / 117.2. Kill A Watt resolution is 0.01 A. |
| Power factor | ~0.27 | P ÷ S = 1.2 / 4.5. Confirm against the Kill A Watt PF display. |
| Reactive power Q | ~4.3 VAR | √(S² − P²) |

### ADC baseline (bias only, 14-bit)
| Condition | Mean (counts) | Std (counts) | Mean (V) | Min | Max | Samples/s |
|---|---|---|---|---|---|---|
| With 10 µF cap | *pending* | | | | | |
| Without cap | *pending* | | | | | |

### Observations
- First breadboard barrel-jack measurement read near 0 V because of a connection issue. Re-seating the jack and matching jumper rows to jack pins fixed it.
- The adapter's floating switch pin shows ~2.25 VAC of phantom voltage on a 10 MΩ meter input. It's not a real signal.
- Voltage channel headroom: 10.18 VAC → 14.4 V peak → 1.31 V peak after the ÷11 divider (100 k / 10 k). On a 2.5 V bias that swings 1.19–3.81 V, inside the 0–5 V ADC range. At +5% mains (126 V) the peak is ~1.41 V, still safe.
- The unloaded adapter is a low-PF inductive load (PF ≈ 0.27): magnetizing current dominates, and Q ≈ 3.6 × P. This is a useful first test case for the analyzer's power-triangle calculation.

### Next session
1. Measure and sort resistors (burden, bias pair, divider, protection).
2. CT label and winding check; Arduino 5V pin.
3. Build the bias network, run `bias_noise_test`, and fill in the ADC baseline table.
