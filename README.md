JsquaredZKITTSCANNER
====================

Knight Rider (KITT) style LED scanner for Arduino, using the SoftPWM library.

Features
--------

- Two scan styles, switched with a pushbutton:
  - **Knight Rider**: one light that snaps on and leaves a 250 ms fading tail
  - **Cylon**: a soft, symmetric glow (center at full brightness, neighbors at 25%) with 120 ms fades so it glides
- Switching modes restarts the sweep from pin 2
- Built-in LED on pin 13 is on while in Cylon mode
- Software PWM on every LED pin (no hardware PWM pins needed)
- Pot on A1 controls scan speed (25 to 400 ms per LED), with a short pause at each end
- Pot on A0 controls maximum LED brightness (40% to 100%), i.e. power consumption
- Non-blocking `millis()` timing, so the button is read constantly and never missed mid-sweep
- Settings printed over serial at 115200 baud at startup, on each mode change, and once per sweep if a pot has moved

Wiring
------

- LEDs on digital pins 2 to 10, left to right, each through a resistor
- Speed pot wiper on A1
- Brightness pot wiper on A0
- Momentary pushbutton between pin 11 and GND (no resistor needed; the pin uses `INPUT_PULLUP`)

Tuning
------

The constants near the top of the sketch control the look:

- `KR_FADE_UP`, `KR_FADE_DOWN` fade times in ms for Knight Rider mode
- `CY_FADE_UP`, `CY_FADE_DOWN` fade times in ms for Cylon mode
- `CY_SIDE_PERCENT` brightness of the Cylon neighbors as a percent of max

Simulator
---------

`simulator/index.html` runs this exact sketch on a simulated board in your browser: turn the pots, press the mode
button, slow the clock down, or step through the code line by line while watching the LEDs, a PWM trace and the
Serial Monitor. Open the file in any modern browser; no install needed.

Requires the SoftPWM library (Library Manager: "SoftPWM" by Brett Hagman).
