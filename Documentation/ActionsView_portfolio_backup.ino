// Backup of portfolio version (before hello-world display test).
// Copy sections into ActionsView.ino when the TFT works, or merge with care (single setup/loop).

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <TFT_eSPI.h>
#include <ArduinoJson.h>
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";
const char* apiKey = "YOUR_FINNHUB_KEY";

const unsigned long WIFI_TIMEOUT_MS = 20000;

float qqqm = 0;
float ttwo = 0;
float ttd = 0;
float iwda = 0;
float vwce = 0;

float portfolio = 0;

static bool httpsGet(const String& url, String& outBody, int& outCode) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(20000);
  if (!http.begin(client, url)) {
    outCode = -1;
    return false;
  }
  outCode = http.GET();
  if (outCode == 200) {
    outBody = http.getString();
  }
  http.end();
  return outCode == 200;
}

float getFinnhubPrice(String symbol) {
  String url =
      "https://finnhub.io/api/v1/quote?symbol=" + symbol + "&token=" + apiKey;
  String payload;
  int httpCode = 0;
  if (!httpsGet(url, payload, httpCode)) {
    return 0;
  }
  DynamicJsonDocument doc(1024);
  if (deserializeJson(doc, payload)) {
    return 0;
  }
  float price = doc["c"];
  if (price <= 0) price = doc["pc"];
  return price;
}

float getYahooPrice(String symbol) {
  String url =
      "https://query1.finance.yahoo.com/v7/finance/quote?symbols=" + symbol;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(20000);
  if (!http.begin(client, url)) {
    return 0;
  }
  http.addHeader("User-Agent", "Mozilla/5.0 (compatible; ESP32/1.0)");
  int httpCode = http.GET();
  if (httpCode != 200) {
    http.end();
    return 0;
  }
  String payload = http.getString();
  http.end();
  DynamicJsonDocument doc(4096);
  if (deserializeJson(doc, payload)) {
    return 0;
  }
  if (!doc["quoteResponse"]["result"].is<JsonArray>()) {
    return 0;
  }
  JsonArray results = doc["quoteResponse"]["result"].as<JsonArray>();
  if (results.size() == 0) {
    return 0;
  }
  float price = results[0]["regularMarketPrice"];
  return price;
}

float getUsdToEur() {
  String url =
      String("https://finnhub.io/api/v1/forex/rates?base=USD&token=") + apiKey;
  String payload;
  int httpCode = 0;
  if (!httpsGet(url, payload, httpCode)) {
    return 0.92f;
  }
  DynamicJsonDocument doc(4096);
  if (deserializeJson(doc, payload)) {
    return 0.92f;
  }
  float eur = doc["quote"]["EUR"];
  if (eur <= 0) eur = 0.92f;
  return eur;
}

void drawScreen() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("MY PORTFOLIO");
  tft.setTextColor(TFT_GREEN);
  tft.setTextSize(3);
  tft.setCursor(10, 40);
  tft.println(String(portfolio, 2) + " EUR");
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 90);
  tft.println("QQQM: " + String(qqqm, 2));
  tft.setCursor(10, 110);
  tft.println("TTWO: " + String(ttwo, 2));
  tft.setCursor(10, 130);
  tft.println("TTD x2: " + String(ttd, 2));
  tft.setCursor(10, 150);
  tft.println("IWDA: " + String(iwda, 2));
  tft.setCursor(10, 170);
  tft.println("VWCE: " + String(vwce, 2));
}

void showStatus(const char* line1, const char* line2 = nullptr) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 100);
  tft.println(line1);
  if (line2) {
    tft.setCursor(10, 130);
    tft.println(line2);
  }
}

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(20, 100);
  tft.println("Connecting WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED &&
         (millis() - start) < WIFI_TIMEOUT_MS) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() != WL_CONNECTED) {
    showStatus("WiFi failed", "Check SSID/password");
    return;
  }
  showStatus("WiFi OK", "Loading prices...");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    showStatus("WiFi lost", "Reconnecting...");
    WiFi.disconnect();
    WiFi.begin(ssid, password);
    delay(2000);
    return;
  }
  showStatus("Updating prices...", "Please wait");
  float usdEur = getUsdToEur();
  qqqm = getFinnhubPrice("QQQM") * usdEur;
  delay(1000);
  ttwo = getFinnhubPrice("TTWO") * usdEur;
  delay(1000);
  ttd = getFinnhubPrice("TTD") * 2 * usdEur;
  delay(1000);
  iwda = getYahooPrice("IWDA.AS");
  delay(1000);
  vwce = getYahooPrice("VWCE.DE");
  delay(1000);
  portfolio = qqqm + ttwo + ttd + iwda + vwce;
  drawScreen();
  delay(60000);
}
