#include <SoftwareSerial.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

unsigned char buffer_RTT[4] = {0};
uint8_t CS;
#define COM 0x55
int Distance = -1, lastStableDistance = -1;
unsigned long stableStartTime = 0;

SoftwareSerial mySerial(2, 3);

// For the SSD1306 OLED display Module
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C
#define OLED_RESET 4
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }

  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);
  // display.setTextColor(WHITE);
  display.setTextColor(SSD1306_WHITE);// Draw white text
  display.setCursor(0,20);             // Start at top-left corner
  display.println(F("Depth Init"));
  display.display();
  delay(2000);
  //display.setTextSize(2);
}

void loop() {
  mySerial.write(COM); // COM = 0X55
  delay(100);

  if (mySerial.available() > 0) {
    delay(4);
    if (mySerial.read() == 0xff) {
      buffer_RTT[0] = 0xff;
      for (int i = 1; i < 4; i++) {
        buffer_RTT[i] = mySerial.read();
      }
      CS = buffer_RTT[0] + buffer_RTT[1] + buffer_RTT[2];

      if (buffer_RTT[3] == CS) {
        int newDistance = (buffer_RTT[1] << 8) + buffer_RTT[2];

        if (Distance == -1) {  
          // First valid reading, set immediately
          Distance = newDistance;
          lastStableDistance = newDistance;
          stableStartTime = millis();
          updateDisplay(lastStableDistance);
        } else if (newDistance == Distance) {
          // Check if stable for 500ms
          if (millis() - stableStartTime >= 500 && newDistance != lastStableDistance) {
            lastStableDistance = newDistance;
            updateDisplay(lastStableDistance);
          }
        } else {
          // Reset stability timer on change
          Distance = newDistance;
          stableStartTime = millis();
        }

        Serial.print("Current Depth: ");
        Serial.print(Distance);
        Serial.println("mm");
      }
    }
  }
}

void updateDisplay(int value) {
  display.clearDisplay();
  display.setCursor(10, 10);
  display.println("Depth: ");
  display.setCursor(10, 30);
  display.print(value);
  display.print("mm");
  // display.setCursor(10, 50);
  // display.print(value*0.00328084); // feet
  // display.print("feet");
  display.display();
}
