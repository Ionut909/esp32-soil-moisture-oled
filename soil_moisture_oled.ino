#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_SDA 4
#define OLED_SCL 5
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define MOISTURE_PIN 1

// Calibration values (12-bit ADC)
int dryValue = 4095;
int wetValue = 1200;

// Average multiple ADC readings for stability
int readMoisture(int pin) {
  const int samples = 20;
  long total = 0;
  for (int i = 0; i < samples; i++) {
    total += analogRead(pin);
    delay(10);
  }
  return total / samples;
}

// OLED status icons
void drawDroplet(int x, int y) {
  display.drawCircle(x, y + 6, 6, SSD1306_WHITE);
  display.drawTriangle(x - 5, y + 4, x + 5, y + 4, x, y - 6, SSD1306_WHITE);
}

void drawCheck(int x, int y) {
  display.drawLine(x - 6, y + 5, x - 1, y + 10, SSD1306_WHITE);
  display.drawLine(x - 1, y + 10, x + 8, y - 2, SSD1306_WHITE);
}

void drawX(int x, int y) {
  display.drawLine(x - 6, y - 6, x + 6, y + 6, SSD1306_WHITE);
  display.drawLine(x + 6, y - 6, x - 6, y + 6, SSD1306_WHITE);
}

void setup() {
  Serial.begin(9600);
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("SSD1306 initialization failed!");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  int adcValue = readMoisture(MOISTURE_PIN);

  int moisturePercent = map(adcValue, dryValue, wetValue, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  Serial.print("ADC=");
  Serial.print(adcValue);
  Serial.print("  Moisture=");
  Serial.print(moisturePercent);
  Serial.println("%");

  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.println("Moisture");

  display.setTextSize(3);
  display.setCursor(0, 30);
  display.print(moisturePercent);
  display.print("%");

  int sx = 105, sy = 35;

  if (moisturePercent < 30) {
    drawDroplet(sx, sy); // Low moisture - needs watering
  } else if (moisturePercent < 70) {
    drawCheck(sx, sy);   // Optimal moisture
  } else {
    drawX(sx, sy);       // Too wet
  }

  display.display();
  delay(800);
}
