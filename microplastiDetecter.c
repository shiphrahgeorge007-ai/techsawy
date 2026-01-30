#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int sensorPin = A0;
int greenLED = 6;
int redLED = 7;

void setup() {
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not detected");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  Serial.println(sensorValue);

  display.clearDisplay();
  display.setCursor(0, 10);
  display.print("Microplastic Test");

  display.setCursor(0, 30);
  display.print("Sensor: ");
  display.print(sensorValue);

  if (sensorValue < 400) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

    display.setCursor(0, 50);
    display.print("Water: CLEAN");
  } else {
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

    display.setCursor(0, 50);
    display.print("Pollutants DETECTED");
  }

  display.display();
  delay(1000);
}
