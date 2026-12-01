/*
  JsquaredZ KITT Scanner
  9 LEDs on pins 2-10 sweep back and forth using SoftPWM fades.

  Controls
    A0 pot     : max brightness, 40-100 %
    A1 pot     : scan speed, 25-400 ms per step
    Pin 11     : momentary button to GND, switches the scan style
                   Knight Rider: one light with a long fading tail
                   Cylon:        a soft, symmetric glow that glides
    Pin 13 LED : on while in Cylon mode

  Serial Monitor at 115200 baud shows the settings when they change.
*/
#include <SoftPWM.h>

const uint8_t NUM_LEDS = 9;
const uint8_t leds[NUM_LEDS] = {2, 3, 4, 5, 6, 7, 8, 9, 10};

const uint8_t BRIGHTNESS_POT = A0;
const uint8_t SPEED_POT      = A1;
const uint8_t MODE_BUTTON    = 11;
const uint8_t MODE_LED       = LED_BUILTIN;

enum ScanMode { KNIGHT_RIDER, CYLON };
ScanMode mode = KNIGHT_RIDER;

// Fade times: ms for a full 0-255 ramp
const uint16_t KR_FADE_UP = 50,  KR_FADE_DOWN = 250;  // snap on, long tail
const uint16_t CY_FADE_UP = 120, CY_FADE_DOWN = 120;  // soft and symmetric
const uint8_t  CY_SIDE_PERCENT = 25;  // Cylon neighbors, as % of max brightness

int8_t pos = 0;                 // LED at the center of the scan
int8_t dir = 1;                 // +1 = toward pin 10, -1 = toward pin 2
unsigned long lastStep = 0;
unsigned long stepInterval = 0;


// Brightness pot: maps 0-1023 to 40-100 %
int pwmMaxAdjPosition() {
  int potData = analogRead(BRIGHTNESS_POT);
  return 40 + (long)potData * 60 / 1023;
}

// Speed pot: maps 0-1023 to 25-400 ms per step
int scanDelay() {
  int potA1Data = analogRead(SPEED_POT);
  return 25 + (long)potA1Data * 375 / 1023;
}

// Pause at each end of the sweep: 1/5 of the step time, 5-80 ms
int bounceDelay() {
  return scanDelay() / 5;
}


// Light the LEDs around the current position for the active mode
void drawScanner(int maxPercent) {
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    int distance = abs((int)i - pos);
    uint8_t percent = 0;
    if (distance == 0) {
      percent = maxPercent;
    } else if (mode == CYLON && distance == 1) {
      percent = maxPercent * CY_SIDE_PERCENT / 100;
    }
    SoftPWMSetPercent(leds[i], percent);
  }
}

void setMode(ScanMode newMode) {
  mode = newMode;
  if (mode == CYLON) {
    SoftPWMSetFadeTime(ALL, CY_FADE_UP, CY_FADE_DOWN);
  } else {
    SoftPWMSetFadeTime(ALL, KR_FADE_UP, KR_FADE_DOWN);
  }
  digitalWrite(MODE_LED, mode == CYLON ? HIGH : LOW);
  pos = 0;                      // restart the sweep from pin 2
  dir = 1;
  drawScanner(pwmMaxAdjPosition());
  stepInterval = scanDelay();   // and restart the step timing
  lastStep = millis();
  printSettings();
}

// Debounced button: each press toggles the mode
void checkModeButton() {
  static bool lastReading = HIGH;
  static bool stableState = HIGH;
  static unsigned long lastChange = 0;

  bool reading = digitalRead(MODE_BUTTON);
  if (reading != lastReading) {
    lastChange = millis();
    lastReading = reading;
  }
  if (millis() - lastChange > 30 && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {
      setMode(mode == CYLON ? KNIGHT_RIDER : CYLON);
    }
  }
}

// Move one LED along; pause a little longer at each end
void stepScanner() {
  pos += dir;
  bool atEnd = (pos == 0 || pos == NUM_LEDS - 1);
  if (atEnd) {
    dir = -dir;
  }
  drawScanner(pwmMaxAdjPosition());
  stepInterval = scanDelay() + (atEnd ? bounceDelay() : 0);
  if (pos == 0) {
    printSettingsIfChanged();
  }
}

int printedScan = -100;  // values last sent to the Serial Monitor
int printedPwm  = -100;

void printSettings() {
  printedScan = scanDelay();
  printedPwm  = pwmMaxAdjPosition();
  Serial.println(F("------ Settings ------"));
  Serial.print(F("Mode: "));
  Serial.println(mode == CYLON ? F("Cylon") : F("Knight Rider"));
  Serial.print(F("Scan delay (ms): "));
  Serial.println(printedScan);
  Serial.print(F("Bounce delay (ms): "));
  Serial.println(printedScan / 5);
  Serial.print(F("Max brightness (%): "));
  Serial.println(printedPwm);
}

// Print once per sweep, only if a pot has moved
void printSettingsIfChanged() {
  if (abs(scanDelay() - printedScan) > 2 || abs(pwmMaxAdjPosition() - printedPwm) > 1) {
    printSettings();
  }
}


void setup() {
  Serial.begin(115200);
  pinMode(MODE_BUTTON, INPUT_PULLUP);
  pinMode(MODE_LED, OUTPUT);

  SoftPWMBegin();
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    SoftPWMSet(leds[i], 0);
  }

  setMode(KNIGHT_RIDER);  // sets fades, lights pin 2 and starts the step timing
}

void loop() {
  checkModeButton();

  unsigned long now = millis();
  if (now - lastStep >= stepInterval) {
    lastStep = now;
    stepScanner();
  }
}
