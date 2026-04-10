// 2.8" ESP32-32E board quick hardware check
// RGB LED is common-anode on this board (LOW = ON, HIGH = OFF)
#include <Arduino_GFX_Library.h>

constexpr int LED_RED_PIN = 22;
constexpr int LED_GREEN_PIN = 16;
constexpr int LED_BLUE_PIN = 17;
constexpr int TFT_BACKLIGHT_PIN = 21;

Arduino_DataBus *bus = new Arduino_ESP32SPI(2 /* DC */, 15 /* CS */, 14 /* SCK */, 13 /* MOSI */, 12 /* MISO */);
Arduino_GFX *gfx = new Arduino_ILI9341(bus, GFX_NOT_DEFINED /* RST */, 0 /* rotation */, false /* IPS */);

void turnAllLedsOff() {
  digitalWrite(LED_RED_PIN, HIGH);
  digitalWrite(LED_GREEN_PIN, HIGH);
  digitalWrite(LED_BLUE_PIN, HIGH);
}

void showHelloWorldOnDisplay() {
  gfx->fillScreen(RGB565_BLACK);
  gfx->setTextColor(RGB565_WHITE);
  gfx->setCursor(60, 120);
  gfx->setTextSize(3);
  gfx->println("Hello");
  gfx->setCursor(60, 160);
  gfx->println("World");
}

void setup() {
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_BLUE_PIN, OUTPUT);
  turnAllLedsOff();

  pinMode(TFT_BACKLIGHT_PIN, OUTPUT);
  digitalWrite(TFT_BACKLIGHT_PIN, HIGH);

  Serial.begin(115200);
  delay(300);
  Serial.println("Hello World from ESP32-32E hardware check");
  Serial.println("Expect Hello World on TFT and RGB LED cycle");

  if (!gfx->begin()) {
    Serial.println("Display init failed");
    return;
  }

  showHelloWorldOnDisplay();
}

void loop() {
  Serial.println("Hello World");

  digitalWrite(LED_RED_PIN, LOW);
  digitalWrite(LED_GREEN_PIN, HIGH);
  digitalWrite(LED_BLUE_PIN, HIGH);
  delay(500);

  digitalWrite(LED_RED_PIN, HIGH);
  digitalWrite(LED_GREEN_PIN, LOW);
  digitalWrite(LED_BLUE_PIN, HIGH);
  delay(500);

  digitalWrite(LED_RED_PIN, HIGH);
  digitalWrite(LED_GREEN_PIN, HIGH);
  digitalWrite(LED_BLUE_PIN, LOW);
  delay(500);
}
