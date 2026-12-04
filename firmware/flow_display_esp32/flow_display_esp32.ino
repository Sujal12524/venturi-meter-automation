/*
 * Venturi-Meter Automation - ESP32 flow rate display
 *
 * Counts pulses from a YF-S403 hall-effect flow sensor and shows the
 * flow rate (L/min) on a Nokia 5110 (PCD8544) LCD. Also prints flow rate
 * and cumulative volume to the Serial Monitor (115200 baud).
 *
 * Libraries: Adafruit GFX Library, Adafruit PCD8544 Nokia 5110 LCD
 */
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>

#define SENSOR 27                  // flow sensor signal pin

// Pulses per second per (L/min); adjust for your sensor / calibration
float calibrationFactor = 4.5;

const int interval = 1000;         // measurement window (ms)
unsigned long previousMillis = 0;

volatile byte pulseCount = 0;
byte pulse1Sec = 0;
float flowRate = 0.0;              // L/min
unsigned int flowMilliLitres = 0;
unsigned long totalMilliLitres = 0;

// Adafruit_PCD8544(CLK, DIN, D/C, CE, RST)
Adafruit_PCD8544 display = Adafruit_PCD8544(18, 23, 4, 15, 2);
int contrastValue = 60;            // default LCD contrast

// Horizontal offset for the "Flowrate" label (scrolls 0..33 to limit burn-in)
int labelOffset = 0;

void IRAM_ATTR pulseCounter() {
  pulseCount++;
}

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR, INPUT_PULLUP);

  display.begin();
  display.setContrast(contrastValue);

  attachInterrupt(digitalPinToInterrupt(SENSOR), pulseCounter, FALLING);
  displayText();
  delay(100);
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis > interval) {
    pulse1Sec = pulseCount;
    pulseCount = 0;

    // The loop may not run in exactly 1 s, so scale by the real elapsed time,
    // then apply the calibration factor to get litres/minute.
    flowRate = ((1000.0 / (millis() - previousMillis)) * pulse1Sec) / calibrationFactor;
    previousMillis = millis();

    // L/min -> mL passed during this ~1 s interval; add to running total
    flowMilliLitres = (flowRate / 60) * 1000;
    totalMilliLitres += flowMilliLitres;

    Serial.print("Flow rate: ");
    Serial.print(int(flowRate));
    Serial.print("L/min");
    Serial.print("\t");
    Serial.print("Output Liquid Quantity: ");
    Serial.print(totalMilliLitres);
    Serial.print("mL / ");
    Serial.print(totalMilliLitres / 1000);
    Serial.println("L");

    display.setContrast(contrastValue);
    displayText();
  }
}

void displayText() {
  display.clearDisplay();
  display.setTextColor(BLACK);

  display.setTextSize(1);
  display.setCursor(labelOffset, 1);
  display.println("Flowrate");

  display.setTextSize(3);
  display.setCursor(22, 20);
  display.print(int(flowRate));

  display.setTextSize(1);
  display.setCursor(54, 40);
  display.print("L/min");

  display.display();

  labelOffset++;
  if (labelOffset == 34) labelOffset = 0;
}
