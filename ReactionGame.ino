#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LED_PIN 2
#define BUTTON_PIN 4
#define OLED_SDA 21
#define OLED_SCL 5

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

volatile bool buttonPressed = false;

// ---------------- BUTTON TASK -----------------
void ButtonTask(void *pvParameters) {
  while (1) {
    if (digitalRead(BUTTON_PIN) == LOW) {  
      buttonPressed = true;
      digitalWrite(LED_PIN, HIGH);
    } else {
      buttonPressed = false;
      digitalWrite(LED_PIN, LOW);
    }

    vTaskDelay(20 / portTICK_PERIOD_MS); 
  }
}

// ---------------- OLED TASK -----------------
void OLEDTask(void *pvParameters) {
  while (1) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 15);

    if (buttonPressed) {
      display.println("GO!");
    } else {
      display.println("WAIT...");
    }

    display.display();
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// ---------------- SETUP -----------------
void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.begin(115200);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 init failed");
    while (1);
  }

  display.clearDisplay();
  display.display();

  xTaskCreate(ButtonTask, "Button Task", 1000, NULL, 1, NULL);
  xTaskCreate(OLEDTask, "OLED Task", 2000, NULL, 1, NULL);
}

void loop() {
  // RTOS tasks run automatically
}