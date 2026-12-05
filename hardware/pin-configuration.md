# Reconstructed wiring — not original pinout

| Function | GPIO |
|---|---|
| Left motor IN1/IN2 | 25 / 26 |
| Right motor IN3/IN4 | 27 / 13 |
| Conveyor IN1/IN2 | 21 / 19 |
| Ultrasonic trigger/echo | 18 / 35 |
| HX711 data/clock | 34 / 32 |
| Common driver enable | 23 |

Historical drawing appears to use GPIO34 and 35 for HX711 signals; both are input-only, so clock must move. GPIO12 is a boot strap; moved motor input to 27. Historical ultrasonic signals appear on 18/5; revised echo to 35. Confirm actual module pin labels and motor polarity. The second driver vibration channel is intentionally disabled (EN low, inputs low); no wildlife efficacy established.

Remove used EN jumpers and connect used EN inputs to GPIO23 with external 10k pull-down. Verify 3.3 V logic compatibility. Connect signal grounds, use correctly rated motor supplies and fuses, level-shift 5 V echo and HX711 outputs as required, never feed 5 V into ESP32 GPIO. Verify driver regulator jumper configuration and do not tie independent regulator outputs together. Use a physical motor-power cutoff. Test on dry bench with motors disconnected first. Do not use the historical diagram as a safe wiring guide.
