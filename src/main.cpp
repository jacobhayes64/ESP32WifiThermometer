#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SDA_PIN 5
#define SCL_PIN 6
#define OLED_ADDR 0x3C

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define ADC_PIN 1   // GPIO1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void drawCenteredText(const char* text, int centerX, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  display.setCursor(centerX - (w / 2), y);
  display.print(text);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED failed");
    while (true);
  }

  display.clearDisplay();
}

void loop() {
int raw = 0;

for (int i = 0; i < 10; i++) {
  raw += analogRead(ADC_PIN);
  delay(2);
}

raw /= 10;
 // Convert to voltage (ESP32-C3 is 12-bit → 0–4095)
float voltage = raw * (3.3 / 4095.0);

float Rfixed = 83100;
float Vcc = 3.3;

float Rtherm = Rfixed * voltage / (Vcc - voltage);

float beta = 3950.0;      // common guess
float R0 = 100000;      // 100k at 25C
float T0 = 298.15;        // 25C in Kelvin

float tempK = 1.0 / ((1.0 / T0) + (1.0 / beta) * log(Rtherm / R0));
float tempC = tempK - 273.15;



 

  char buffer[32];
  char buffer2[32];
  sprintf(buffer2, "T: %.2f C", tempC);
  sprintf(buffer, "V: %.2f V", voltage);

  Serial.println(buffer);
  Serial.println(buffer2);


  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  // center at your discovered point
  drawCenteredText(buffer, 60, 40);
  drawCenteredText(buffer2, 60, 50);


  display.display();

  delay(500);
}
