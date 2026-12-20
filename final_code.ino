/*
  ---------------------------------------------------------------------------
  Reconstruction note, 20 December 2026

  This file was committed truncated: it stopped in the middle of loop(), at a
  dangling "// ---- Read" comment, 47 lines in.

  Everything up to and including the MQ-135 read is the file as committed.
  The rest of loop() below that point was reconstructed on 20 December 2026
  from what this file already sets up (DHT22 on PA1, MQ-135 on PA0, the
  GP2Y1010 with its LED on PA8 and its output on PA2, a 16x2 LCD, serial at
  115200) and from the dust conversion used in main.c of this repository.
  It has not been run on hardware in the environment where it was repaired.

  Two things in the definitions above are left as she wrote them:
    - PA2 is defined twice, once as the dust sensor's analog input and once as
      the LCD RS line. The file compiles, but the two cannot share a pin; move
      the LCD RS line to a free pin before wiring this up.
    - The dust LED polarity here (high = LED on) follows main.c. The usual
      GP2Y1010 driver transistor inverts that; check the board.
  ---------------------------------------------------------------------------
*/

#include <LiquidCrystal.h>
#include <DHT.h>

// ---------- Pin Definitions ----------
#define DHT_PIN PA1
#define DHT_TYPE DHT22

#define MQ135_PIN PA0         // MQ135 A0 → STM32 PA0 (analog in)
#define GP2Y_LED_PIN PA8      // GP2Y1010 IR LED control via 150Ω resistor
#define GP2Y_ANALOG_PIN PA2   // GP2Y1010 Vo → STM32 PA2 (analog in)

#define RS_PIN PA2
#define E_PIN  PA3
#define D4_PIN PA4
#define D5_PIN PA5
#define D6_PIN PA6
#define D7_PIN PA7

LiquidCrystal lcd(RS_PIN, E_PIN, D4_PIN, D5_PIN, D6_PIN, D7_PIN);
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  // Serial Monitor output via USB-to-TTL
  Serial.begin(115200);
  Serial.println("STM32 Environmental Station v1");

  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("Env. Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Init sensors...");
  delay(2000);
  lcd.clear();

  dht.begin();
  pinMode(GP2Y_LED_PIN, OUTPUT);
}

void loop() {
  // ---- Read DHT22 ----
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // ---- Read MQ135 ----
  int airQualityRaw = analogRead(MQ135_PIN);
  // ---- Read GP2Y1010 dust sensor ----
  // Pulse the LED, sample 280 us later while it is still on, then let the
  // emitter rest for the remainder of the 10 ms period.
  digitalWrite(GP2Y_LED_PIN, HIGH);
  delayMicroseconds(280);
  int dustRaw = analogRead(GP2Y_ANALOG_PIN);
  delayMicroseconds(40);
  digitalWrite(GP2Y_LED_PIN, LOW);
  delayMicroseconds(9680);

  // ---- Convert ----
  float dustVoltage = dustRaw * (3.3f / 4095.0f);
  float dustDensity = (dustVoltage - 0.6f) * 170.0f;   // ug/m3, same curve as main.c
  if (dustDensity < 0) dustDensity = 0;

  // ---- Serial ----
  Serial.print("T=");
  Serial.print(temperature, 1);
  Serial.print("C RH=");
  Serial.print(humidity, 1);
  Serial.print("% MQ135=");
  Serial.print(airQualityRaw);
  Serial.print(" dust=");
  Serial.print(dustDensity, 1);
  Serial.println(" ug/m3");

  // ---- 16x2 LCD ----
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("AQ:");
  lcd.print(airQualityRaw);
  lcd.print(" D:");
  lcd.print(dustDensity, 0);

  delay(2000);   // DHT22 will not answer more often than every 2 s
}
