# Historical hardware

The original circuit diagram shows an ESP32 development board, ESP32-CAM, HC-SR04-style ultrasonic module, load cell amplifier, two L298N-style motor drivers, two propulsion motors, a geared motor and a vibration motor. Separate 5 V, 6 V and 12 V supplies are depicted.

Before reconstructing firmware, verify GPIO labels, motor voltage ratings, shared signal grounds, driver enable wiring and sensor logic levels. ESP32 GPIO is not 5 V tolerant; a 5 V ultrasonic echo requires appropriate level shifting. The historical drawing is not a validated wiring guide. The vibration mechanism was a concept, not a proven wildlife protection system.
