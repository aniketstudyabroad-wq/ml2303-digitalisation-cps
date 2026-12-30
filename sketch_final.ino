#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

String currentTask = "";

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // loop forever
  }

  display.setRotation(2); // Flip if OLED is mounted upside-down
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Waiting for task...");
  display.display();
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    Serial.println("Received: " + input); // Debug via serial monitor

    if (input == "All tasks done!") {
      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("✅ All tasks done!");
      display.display();
    } 
    else if (input == "ERROR: wrong part") {
      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("❌ Wrong part!");
      display.display();
      delay(2000); // Show for 2 seconds
      showCurrentTask(); // Go back to current task
    } 
    else if (input.startsWith("Remove ")) {
      currentTask = input.substring(7); // remove "Remove " prefix
      showCurrentTask();
    }
  }
}

void showCurrentTask() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Remove:");
  display.println(currentTask);
  display.display();
}
