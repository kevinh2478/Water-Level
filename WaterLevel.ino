#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <TM1637.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
TM1637 tm(2, 3);

byte red_LED = 5;
byte green_LED = 6;
byte buzzer_pin = 8;

void setup() {
  Serial.begin(9600);
  tm.begin();

  pinMode(red_LED, OUTPUT);
  pinMode(green_LED, OUTPUT);
  pinMode(buzzer_pin, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();
}

void loop() {
  int sensorValue = analogRead(A0);
  int percent = map(sensorValue, 2, 650, 0, 100);
  percent = constrain(percent, 0, 100);

  Serial.println(percent);

  // Update TM1637 display
  tm.clearScreen();
  tm.display(percent);

  // Update LEDs and buzzer
  bool isAlert = (percent >= 85);
  digitalWrite(red_LED, isAlert ? HIGH : LOW);
  digitalWrite(green_LED, isAlert ? LOW : HIGH);
  digitalWrite(buzzer_pin, isAlert ? HIGH : LOW);

  // Update 128x64 OLED display
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("Level: "));
  display.print(isAlert ? F("ALERT (>=85%)") : F("NORMAL"));

  display.setTextSize(3);
  display.setCursor(0, 20);
  display.print(percent);
  display.println(F("%"));

  // Progress bar along the bottom
  display.drawRect(0, 52, 128, 10, SSD1306_WHITE);
  int barWidth = map(percent, 0, 100, 0, 124);
  if (barWidth > 0) {
    display.fillRect(2, 54, barWidth, 6, SSD1306_WHITE);
  }

  display.display();

  delay(200);
}